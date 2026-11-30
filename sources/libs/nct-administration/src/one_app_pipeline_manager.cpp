#include "nct_administration/one_app_pipeline_manager.hpp"
#include "nct_administration/context.hpp"
#include "logging.hpp"

namespace nct::adm {

void OneApplicationPipelineManager::initialize(std::shared_ptr<IPipeline> pipeline) {
  if (pipeline == nullptr) {
    Log::warn(LOG_TAG, "Setting null pipeline for pipeline manager is not recommended.");
  }

  pipeline_ = std::move(pipeline);
}

void OneApplicationPipelineManager::update(const settings::AnalyzedStreams& analyzed_streams) {
  if (pipeline_ == nullptr) {
    Log::error(LOG_TAG, "Pipeline manager is not initialized. Aborting update");
    return;
  }
  std::lock_guard lg(mutex_);

  std::map<UUID, StreamSettings> requested_streams;
  std::transform(analyzed_streams.begin(), analyzed_streams.end(),
                 std::inserter(requested_streams, requested_streams.end()),
                 [](const auto& pair) { return std::make_pair(pair.first, pair.second.stream); });

  const auto non_matching_streams = stream_guardian_.get_streams_with_difference(requested_streams);

  if (!non_matching_streams.empty()) {
    Log::error(LOG_TAG, "Attempt to update already added stream connection parameters. Could not proceed further.");
    throw CannotChangeExistingStreamConnection(fmt::format(
        "Cannot change an existing stream connection for uuids: [{}]", fmt::join(non_matching_streams, ", ")));
  }

  std::set<UUID> requested_streams_ids;
  std::transform(analyzed_streams.begin(), analyzed_streams.end(),
                 std::inserter(requested_streams_ids, requested_streams_ids.end()),
                 [](const auto& pair) { return pair.first; });

  const auto stream_selection = stream_selector_.select(requested_streams_ids);

  Log::info(LOG_TAG, fmt::format("An attempt to perform update sources: adding: {}, removing: {}, updating: {}",
                                 stream_selection.to_add.size(), stream_selection.to_remove.size(),
                                 stream_selection.to_keep.size()));

  auto& settings_manager = adm::Context::get_instance().settings_manager;

  std::set<UUID> streams_with_invalid_analytics_requested;
  std::for_each(analyzed_streams.begin(), analyzed_streams.end(),
                [&streams_with_invalid_analytics_requested, &settings_manager](const auto& pair) {
                  const auto non_matching_streams =
                      settings_manager.get_not_supported_requested_analytics(pair.second.analytics);

                  if (!non_matching_streams.empty()) {
                    Log::warn(LOG_TAG, fmt::format("Given analytics for stream: {} are not supported: [{}]", pair.first,
                                                   non_matching_streams));
                    streams_with_invalid_analytics_requested.insert(pair.first);
                  }
                });

  if (!streams_with_invalid_analytics_requested.empty()) {
    auto details = fmt::format("Requests for streams: [{}] contain not supported analytics.",
                               fmt::join(streams_with_invalid_analytics_requested, ", "));
    Log::warn(LOG_TAG, details);
    throw InvalidAnalyticRequested(details);
  }

  std::for_each(stream_selection.to_add.begin(), stream_selection.to_add.end(),
                [&analyzed_streams, &settings_manager](const UUID& stream_id) {
                  settings_manager.set(stream_id, analyzed_streams.at(stream_id).analytics);
                });
  std::for_each(stream_selection.to_keep.begin(), stream_selection.to_keep.end(),
                [&analyzed_streams, &settings_manager](const UUID& stream_id) {
                  settings_manager.set(stream_id, analyzed_streams.at(stream_id).analytics);
                });
  std::for_each(stream_selection.to_remove.begin(), stream_selection.to_remove.end(),
                [&settings_manager](const UUID& stream_id) { settings_manager.clear_all(stream_id); });

  pipeline_->update_analytics_settings(settings_manager.pipeline_modules());

  auto add_stream_lambda = [this, &requested_streams](const UUID& stream_id) {
    auto stream_entity = StreamEntity{stream_id, requested_streams.at(stream_id)};
    pipeline_->add_source_stream(stream_entity);
  };

  auto remove_stream_lambda = [this](const UUID& stream_id) { pipeline_->remove_source_stream(stream_id); };

  std::for_each(stream_selection.to_add.begin(), stream_selection.to_add.end(), add_stream_lambda);
  std::for_each(stream_selection.to_remove.begin(), stream_selection.to_remove.end(), remove_stream_lambda);

  stream_selector_.update_current(requested_streams_ids);
  stream_guardian_.update_current(requested_streams);
}

OneApplicationStreamsSelection OneApplicationStreamSelector::select(const std::set<UUID>& requested_streams) const {
  OneApplicationStreamsSelection selection;

  std::set_intersection(requested_streams.begin(), requested_streams.end(), current_streams_.begin(),
                        current_streams_.end(), std::inserter(selection.to_keep, selection.to_keep.end()));

  std::set_difference(requested_streams.begin(), requested_streams.end(), current_streams_.begin(),
                      current_streams_.end(), std::inserter(selection.to_add, selection.to_add.end()));

  std::set_difference(current_streams_.begin(), current_streams_.end(), requested_streams.begin(),
                      requested_streams.end(), std::inserter(selection.to_remove, selection.to_remove.end()));

  return selection;
}

void OneApplicationStreamSelector::update_current(const std::set<UUID>& requested_streams) {
  current_streams_ = requested_streams;
}

std::set<UUID> OneApplicationStreamGuardian::get_streams_with_difference(
    const std::map<UUID, StreamSettings>& requested_streams) const {
  std::set<UUID> streams_with_difference;

  std::for_each(requested_streams.begin(), requested_streams.end(), [this, &streams_with_difference](const auto& pair) {
    if (current_streams_.contains(pair.first)) {
      const auto& current_settings = current_streams_.at(pair.first);
      const auto& requested_settings = pair.second;

      if (!current_settings.are_essential_info_equal(requested_settings)) {
        streams_with_difference.insert(pair.first);
      }
    }
  });

  return streams_with_difference;
}

void OneApplicationStreamGuardian::update_current(const std::map<UUID, StreamSettings>& current_streams) {
  current_streams_ = current_streams;
}
}