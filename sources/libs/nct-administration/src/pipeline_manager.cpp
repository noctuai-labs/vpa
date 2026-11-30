#include "nct_administration/pipeline_manager.hpp"
#include "nct_administration/context.hpp"
#include "logging.hpp"

#include <algorithm>
#include <fmt/ostream.h>

namespace nct::adm {

bool PipelineManager::validate_offline_mode(const StreamSettings &stream) {
  if (stream.uri.empty()) {
    Log::warn(LOG_TAG, "OFFLINE mode selected but no file with streams (-s or -streams flag) provided");
    return false;
  } else if (const std::string_view offline_uri_start{"file://"}; !stream.uri.starts_with(offline_uri_start)) {
    Log::error(LOG_TAG,
               fmt::format("OFFLINE mode selected. Provided URI should start with \"{}\" but it starts with \"{}\"",
                           offline_uri_start, stream.uri));
    return false;
  }
  return true;
}

void PipelineManager::check_initialized() const {
  if (!pipeline_) throw PipelineManagerNotInitialized();
}

void PipelineManager::initialize(std::shared_ptr<IPipeline> pipeline) {
  if (pipeline == nullptr) {
    Log::warn(LOG_TAG, "Should not set set null pipeline");
  }
  pipeline_ = std::move(pipeline);
}

void PipelineManager::snapshot(const std::string &name) {
  check_initialized();
  pipeline_->snapshot(name);
}

void PipelineManager::enable_analytics(const UUID &stream_uuid, const StreamSettings &stream,
                                       const settings::StreamAnalytics &settings) {
  std::lock_guard lg(mutex_);
  static auto &context = Context::get_instance();
  if (context.app_mode_provider.get_app_mode() == adm::AppMode::OFFLINE && !validate_offline_mode(stream)) {
    throw NoctuaiError("Incorrect OFFLINE mode configuration");
  }
  Log::info(LOG_TAG, fmt::format("Enabling Analytics: stream_uuid: {}", stream_uuid));
  check_initialized();

  const auto &analytics_to_enable = settings.get_analytics();
  auto &settings_manager = context.settings_manager;

  if (!settings_manager.has_stream(stream_uuid)) {
    auto stream_entity = StreamEntity{stream_uuid, stream};
    pipeline_->add_source_stream(stream_entity);
  }

  if (settings_manager.is_any_enabled(stream_uuid, analytics_to_enable)) {
    Log::error(LOG_TAG, fmt::format("Pipeline already has stream [{}] with analytics, enabled", stream_uuid));
    throw AnalyticAlreadyEnabled(stream_uuid);  // should also say which one are enabled.
  }

  update_analytics_unchecked(stream_uuid, settings);
}

void PipelineManager::update_analytics(const UUID &stream_uuid, const settings::StreamAnalytics &settings) {
  std::lock_guard lg(mutex_);
  check_initialized();

  Log::info(LOG_TAG, fmt::format("Updating Analytics: stream uuid: {}", stream_uuid));

  static auto &context = Context::get_instance();
  auto &settings_manager = context.settings_manager;

  if (!settings_manager.has_stream(stream_uuid)) {
    Log::error(LOG_TAG, fmt::format("Attempt to update analytic for unknown stream: {}", stream_uuid));
    throw UnknownStreamError(stream_uuid);
  }

  auto analytics_to_update = settings.get_analytics();
  Analytics invalid;
  for (const auto &task : analytics_to_update) {
    if (!settings_manager.is_enabled(stream_uuid, task)) {
      invalid.insert(task);
    }
  }

  if (!invalid.empty()) {
    Log::error(LOG_TAG, "Cannot update analytic, that was not enabled before");
    throw AnalyticWasNotEnabled(stream_uuid, invalid);
  }

  update_analytics_unchecked(stream_uuid, settings);
}

void PipelineManager::update_analytics_unchecked(const UUID &stream_uuid, const settings::StreamAnalytics &settings) {
  Log::debug(LOG_TAG, fmt::format("Update analytics unchecked, stream_uuid: {}", stream_uuid));

  static auto &context = Context::get_instance();
  auto &settings_manager = context.settings_manager;
  settings_manager.set(stream_uuid, settings);
  pipeline_->update_analytics_settings(settings_manager.pipeline_modules());
}

void PipelineManager::disable_analytics(const UUID &stream_uuid, const Analytics &tasks) {
  std::lock_guard lg(mutex_);
  check_initialized();
  static auto &context = adm::Context::get_instance();
  auto &settings_manager = context.settings_manager;

  Log::info(LOG_TAG, fmt::format("Disabling analytics for stream: {}, currentlys running: {}", stream_uuid,
                                 settings_manager.enabled_analytics()));

  if (!settings_manager.has_stream(stream_uuid)) {
    Log::error(LOG_TAG,
               fmt::format("Attempt to disable analytic for stream that is not currently in use: [stream_id: {}].",
                           stream_uuid));
    throw UnknownStreamError(stream_uuid);
  }

  for (const auto &task : tasks) {
    Log::info(LOG_TAG, fmt::format("Disabling {} task for stream: {}", task, stream_uuid));
    try {
      settings_manager.clear(stream_uuid, task);
    } catch (const UnknownStreamError &error) {
      Log::error(LOG_TAG,
                 fmt::format("Cannot disable task: {} for stream: {} - was not enabled before", task, stream_uuid));
      throw AnalyticWasNotEnabled(stream_uuid, tasks);
    }
  }

  pipeline_->update_analytics_settings(settings_manager.pipeline_modules());

  Log::debug(LOG_TAG, fmt::format("Currently running analytics - before removing stream: {}",
                                  settings_manager.enabled_analytics()));
  if (!settings_manager.has_any_analytics_left(stream_uuid)) {
    disable_stream_unchecked(stream_uuid);
  }
}

void PipelineManager::disable_stream_unchecked(const UUID &stream_uuid) {
  Log::info(LOG_TAG, fmt::format("PipelineManager - disable stream: {}", stream_uuid));

  pipeline_->remove_source_stream(stream_uuid);
  snapshot("remove");
}

const std::vector<UUID> PipelineManager::get_running_streams() const {
  static auto &context = adm::Context::get_instance();
  auto &enabled_analytics = context.settings_manager.enabled_analytics();

  auto uuids = std::vector<UUID>();
  for (const auto &[uuid, _] : enabled_analytics) {
    uuids.push_back(uuid);
  }

  return uuids;
}

void PipelineManager::reset_stream(const UUID &stream_id) {
  check_initialized();

  pipeline_->reset_stream(stream_id);
}

PipelineManagerNotInitialized::PipelineManagerNotInitialized()
    : NoctuaiError("Pipeline manager was not initialized.") {}
}