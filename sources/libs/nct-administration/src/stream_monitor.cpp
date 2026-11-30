#include "nct_administration/stream_monitor.hpp"

#include "nct_administration/pipeline_manager.hpp"
#include "nct_administration/stream_id_mapper.hpp"
#include "nct_administration/pipeline_monitor.hpp"
#include "nct_administration/context.hpp"

#include "logging.hpp"

#include <nct_core/utils/env.hpp>
#include <nct_core/exceptions.hpp>

namespace nct::adm {

StreamMonitorTask::StreamState::StreamState(const datetime::Timestamp &timestamp)
    : added_at(timestamp), changed_at(timestamp) {}

bool StreamMonitorTask::StreamState::operator==(const StreamMonitorTask::StreamState &rhs) const {
  return added_at == rhs.added_at && changed_at == rhs.changed_at && last_seen == rhs.last_seen;
}

bool StreamMonitorTask::StreamState::operator!=(const StreamMonitorTask::StreamState &rhs) const {
  return !(rhs == *this);
}

bool StreamMonitorTask::tick(datetime::Timestamp now) {
  Log::debug(LOG_TAG, fmt::format("Stream Monitor tick at: {}", datetime::to_string(now)));

  auto lg = std::lock_guard(mutex_);

  for (auto &[stream_uuid, state] : streams_) {
    switch (state.status) {
      case (StreamStatus::NOT_CONNECTED):
        check_not_connected(stream_uuid, state, now);
        break;
      case (StreamStatus::CONNECTED):
        check_connected(stream_uuid, state, now);
        break;
      case (StreamStatus::DISCONNECTED):
        check_disconnected(stream_uuid, state, now);
        break;
      case (StreamStatus::NOT_FOUND):
        check_disconnected(stream_uuid, state, now);
        break;
    }
  }
  return true;
}

StreamMonitorTask::StreamMonitorTask(const settings::StreamTimeouts &timeouts)
    : timeouts_(timeouts), broker_(communication::AppBroker::get_instance()) {}

void StreamMonitorTask::register_stream(const UUID &stream_uuid, const datetime::Timestamp &now) {
  Log::debug(LOG_TAG, fmt::format("Registering stream [uuid: {}] in monitor task", stream_uuid));
  if (streams_.find(stream_uuid) != streams_.end()) {
    Log::error(LOG_TAG, fmt::format("Cannot register stream in monitor. UUID [{}] already taken.", stream_uuid));
    throw StreamAlreadyRegistered(stream_uuid);
  }

  streams_.insert(std::make_pair(stream_uuid, StreamState(now)));
}

void StreamMonitorTask::ping_alive(const UUID &stream_uuid, const datetime::Timestamp &now) {
  auto lg = std::lock_guard(mutex_);
  auto iter = streams_.find(stream_uuid);

  if (iter == streams_.end()) {
    Log::error(LOG_TAG, fmt::format("Cannot ping unregistered stream [uuid: {}]", stream_uuid));
    throw UnknownStreamError(stream_uuid);
  }

  auto &state = iter->second;
  state.last_seen = now;
}

void StreamMonitorTask::unregister_stream(const UUID &stream_uuid, const datetime::Timestamp &now) {
  Log::debug(LOG_TAG, fmt::format("Removing stream [uuid: {}] from monitor task", stream_uuid));
  auto lg = std::lock_guard(mutex_);
  auto iter = streams_.find(stream_uuid);

  if (iter == streams_.end()) {
    Log::error(LOG_TAG, fmt::format("Cannot unregistered stream - wasn't registered before [uuid: {}]", stream_uuid));
    throw UnknownStreamError(stream_uuid);
  }

  streams_.erase(iter);
}

void StreamMonitorTask::check_not_connected(const UUID &stream_uuid, StreamState &state,
                                            const datetime::Timestamp &now) {
  if (state.last_seen) {
    update_status(stream_uuid, state, StreamStatus::CONNECTED, now);
    broker_.publish(communication::StreamStatus{stream_uuid, Context::get_instance().app_id_provider.get(),
                                                nct::StreamState::CONNECTED});

    return;
  }

  if ((now - state.added_at) >= timeouts_.not_found) {
    update_status(stream_uuid, state, StreamStatus::NOT_FOUND, now);
    broker_.publish(communication::StreamStatus{stream_uuid, Context::get_instance().app_id_provider.get(),
                                                nct::StreamState::NOT_FOUND});
    return;
  }
}

void StreamMonitorTask::check_connected(const UUID &stream_uuid, StreamState &state, const datetime::Timestamp &now) {
  if (!state.last_seen) {
    Log::error(LOG_TAG, fmt::format("Corrupted state in stream monitor. Affected stream: {}", stream_uuid));
    return;
  }

  auto &last_seen = *state.last_seen;

  if ((now - last_seen) >= timeouts_.connection_lost) {
    update_status(stream_uuid, state, StreamStatus::DISCONNECTED, now);
    broker_.publish(communication::StreamStatus{stream_uuid, Context::get_instance().app_id_provider.get(),
                                                nct::StreamState::CONNECTION_LOST});
    return;
  }
}

void StreamMonitorTask::check_disconnected(const UUID &stream_uuid, StreamState &state,
                                           const datetime::Timestamp &now) {
  if (!state.last_seen) {
    return;
  }

  auto &last_seen = *state.last_seen;
  if ((now - last_seen) <= timeouts_.connection_lost) {
    update_status(stream_uuid, state, StreamStatus::CONNECTED, now);
    broker_.publish(communication::StreamStatus{stream_uuid, Context::get_instance().app_id_provider.get(),
                                                nct::StreamState::CONNECTED});
    return;
  }
}

void StreamMonitorTask::update_status(const UUID &stream_uuid, StreamState &state, StreamStatus status,
                                      const datetime::Timestamp &now) {
  Log::info(LOG_TAG, fmt::format("Stream: [{}] status changed, from: {}, to: {}, at: {}", stream_uuid,
                                 (int)state.status, (int)status, datetime::to_string(now)));

  state.status = status;
  state.changed_at = now;
}

void StreamMonitorTask::reset_stream(const UUID &stream_uuid, const datetime::Timestamp &now) {
  Log::info(LOG_TAG, fmt::format("Resetting stream state: [{}]", stream_uuid));
  auto lg = std::lock_guard(mutex_);

  auto iter = streams_.find(stream_uuid);
  if (iter == streams_.end()) {
    throw InvalidArgument(fmt::format("Stream with UUID: {} was not registered", stream_uuid));
  }
  iter->second = StreamState(now);
}

}
