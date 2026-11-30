#include "nct_administration/stream_id_mapper.hpp"
#include "nct_core/exceptions.hpp"
#include "nct_core/log.hpp"
#include "logging.hpp"

namespace nct::adm {

StreamIDResolver::StreamIDResolver() {
  source_status_connection_ = communication::AppBroker::get_instance().on_source_status_changed(
      [this](const communication::SourceStatus &msg) { on_source_status_changed(msg); });
}

const UUID &StreamIDResolver::get(const StreamID &stream_id) const {
  Log::trace(LOG_TAG, fmt::format("Resolving stream UUID for stream id: {}", stream_id));

  auto right_it = right_id_map_.find(stream_id);
  if (right_it == right_id_map_.end()) {
    Log::error(LOG_TAG, fmt::format("Stream with ID: [{}] was not registered in resolver", stream_id));
    throw StreamNotFoundError(stream_id);
  }

  return right_it->second;
}

StreamID StreamIDResolver::get(const UUID &stream_uuid) const {
  Log::trace(LOG_TAG, fmt::format("Resolving stream ID for uuid: {}", stream_uuid));

  auto it = left_id_map_.find(stream_uuid);
  if (it == left_id_map_.end()) {
    Log::error(LOG_TAG, fmt::format("Stream with UUID: [{}] was not registered in resolver", stream_uuid));
    throw StreamNotFoundError(stream_uuid);
  }
  return it->second;
}

void StreamIDResolver::register_stream(const UUID &stream_uuid, StreamID stream_id) {
  Log::info(LOG_TAG, fmt::format("Registering stream in resolver: [uuid: {}, id: {}]", stream_uuid, stream_id));

  if (left_id_map_.find(stream_uuid) != left_id_map_.end()) {
    Log::error(LOG_TAG,
               fmt::format("Cannot register stream, stream with given UUID [{}] was already registered", stream_uuid));
    throw StreamAlreadyRegisteredError(stream_uuid);
  }

  if (right_id_map_.find(stream_id) != right_id_map_.end()) {
    Log::error(LOG_TAG,
               fmt::format("Cannot register stream, stream with given ID [{}] was already registered", stream_id));
    throw StreamAlreadyRegisteredError(stream_id);
  }

  left_id_map_.insert(std::make_pair(stream_uuid, stream_id));
  right_id_map_[stream_id] = stream_uuid;
}

void StreamIDResolver::unregister_stream(const UUID &stream_uuid) {
  auto left_it = left_id_map_.find(stream_uuid);
  if (left_it == left_id_map_.end()) {
    Log::error(LOG_TAG, fmt::format("Stream with given UUID [{}] was not registered", stream_uuid));
    throw StreamNotFoundError(stream_uuid);
  }

  auto right_it = right_id_map_.find(left_it->second);
  if (right_it != right_id_map_.end()) {
    right_id_map_.erase(right_it);
  }
  left_id_map_.erase(left_it);
}

void StreamIDResolver::unregister_stream(const StreamID &stream_id) {
  auto right_it = right_id_map_.find(stream_id);
  if (right_it == right_id_map_.end()) {
    Log::error(LOG_TAG, fmt::format("Stream with given ID [{}] was not registered", stream_id));
    throw StreamNotFoundError(stream_id);
  }

  auto left_it = left_id_map_.find(right_it->second);
  if (left_it != left_id_map_.end()) {
    left_id_map_.erase(left_it);
  }
  right_id_map_.erase(right_it);
}

void StreamIDResolver::on_source_status_changed(const communication::SourceStatus &status) {
  Log::info(LOG_TAG, fmt::format("ON source status changed: [{}]", status));

  using communication::SourceState;
  switch (status.state) {
    case SourceState::Added:
      register_stream(status.stream_id, status.gst_stream_id);
      break;
    case SourceState::Removed:
      unregister_stream(status.stream_id);
      break;
    default:
      Log::error(LOG_TAG, fmt::format("Received invalid Source Status change message: state: {}", status.state));
  }
}

StreamNotFoundError::StreamNotFoundError(StreamID stream_id)
    : NoctuaiError(fmt::format("Stream with id: {} was not found.", stream_id)) {}

StreamNotFoundError::StreamNotFoundError(const UUID &uuid)
    : NoctuaiError(fmt::format("Stream with uuid: {} was not found.", uuid)) {}

StreamAlreadyRegisteredError::StreamAlreadyRegisteredError(const UUID &uuid)
    : NoctuaiError(fmt::format("Stream with uuid: {} was already registered.", uuid)) {}

StreamAlreadyRegisteredError::StreamAlreadyRegisteredError(const StreamID &stream_id)
    : NoctuaiError(fmt::format("Stream with id: {} was already registered.", stream_id)) {}
}