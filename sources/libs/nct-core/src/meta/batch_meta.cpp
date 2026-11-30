#include "nct_core/meta/batch_meta.hpp"
#include "logging.hpp"

namespace nct::ml::meta {

BatchMeta::BatchMeta(std::map<UUID, FrameMeta> &&meta_map, std::shared_ptr<frames::IBatchedFrames> frames_)
    : meta_map_(std::move(meta_map)), frames(std::move(frames_)) {}

void BatchMeta::merge(const BatchMeta &rhs) {
  for (const auto &[stream_uuid, meta] : rhs.meta_map_) {
    meta_map_[stream_uuid].merge(meta);
  }
}

BatchMeta BatchMeta::create_empty_matching() const {
  std::map<UUID, FrameMeta> result;

  std::for_each(meta_map_.begin(), meta_map_.end(), [&result](const auto &pair) {
    const auto &meta = pair.second;
    result[pair.first] = FrameMeta{meta.stream_id,           TelemetryAnalytics{},       meta.timestamp,
                                   meta.original_resolution, meta.processing_resolution, meta.frame_number};
  });

  return BatchMeta(std::move(result));
}

void BatchMeta::set_creation_timestamp(const datetime::HighResolutionTimestamp &timestamp) {
  if (!creation_timestamp_.has_value()) {
    creation_timestamp_ = timestamp;
    Log::debug(LOG_TAG,
               fmt::format("BatchMeta creation timestamp set to {}", creation_timestamp_->time_since_epoch().count()));
  } else {
    const std::string error_msg{"BatchMeta creation timestamp already set, cannot be set twice!"};
    Log::error(LOG_TAG, error_msg);
    throw NoctuaiError(error_msg);
  }
}

std::optional<datetime::HighResolutionTimestamp> BatchMeta::get_creation_timestamp() const {
  return creation_timestamp_;
}

FrameMeta &BatchMeta::operator[](const UUID &stream_id) {
  if (!meta_map_.contains(stream_id)) {
    throw InvalidIDError(stream_id);
  }

  return meta_map_[stream_id];
}

const FrameMeta &BatchMeta::operator[](const UUID &stream_id) const {
  if (!meta_map_.contains(stream_id)) {
    throw InvalidIDError(stream_id);
  }

  return meta_map_.at(stream_id);
}

bool BatchMeta::contains(const UUID &stream_id) const { return meta_map_.contains(stream_id); }

InvalidIDError::InvalidIDError(const UUID &stream_uuid)
    : NoctuaiError(fmt::format("Stream ID: {} is invalid", stream_uuid)) {}

}