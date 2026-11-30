#include "nct_administration/supervisor.hpp"
#include "nct_administration/pipeline_manager.hpp"

#include "logging.hpp"
#include <nct_core/utils/env.hpp>

namespace nct::adm {

StreamSupervisor::StreamSupervisor(const settings::StreamTimeouts &timeouts,
                                   const datetime::Milliseconds tick_interval) {
  stream_monitor_ = std::make_shared<StreamMonitorTask>(timeouts);
  monitor_task_ = std::make_unique<PeriodicTask>(stream_monitor_, tick_interval.count());
  monitor_task_->start();

  source_status_connection_ = communication::AppBroker::get_instance().on_source_status_changed(
      [this](const communication::SourceStatus &msg) { on_source_status_changed(msg); });
}

StreamSupervisor::~StreamSupervisor() { monitor_task_->stop(); }

void StreamSupervisor::ping_alive(const UUID &stream_uuid, const datetime::Timestamp &now) {
  try {
    stream_monitor_->ping_alive(stream_uuid, now);
  } catch (const NoctuaiError &err) {
    Log::error(LOG_TAG, fmt::format("[supervisor] Failed to ping alive stream, reason: {}", err.what()));
  }
}

void StreamSupervisor::register_stream(const UUID &stream_uuid, const datetime::Timestamp &now) {
  stream_monitor_->register_stream(stream_uuid, now);
}

void StreamSupervisor::unregister_stream(const UUID &stream_uuid, const datetime::Timestamp &now) {
  stream_monitor_->unregister_stream(stream_uuid, now);
}

void StreamSupervisor::reset_stream(const UUID &stream_uuid, const datetime::Timestamp &now) {
  stream_monitor_->reset_stream(stream_uuid, now);
}

void StreamSupervisor::on_source_status_changed(const communication::SourceStatus &msg) {
  using communication::SourceState;
  switch (msg.state) {
    case SourceState::Added:
      register_stream(msg.stream_id, msg.timestamp);
      break;
    case SourceState::Removed: {
      unregister_stream(msg.stream_id, msg.timestamp);
      break;
    }
    case SourceState::Reset: {
      reset_stream(msg.stream_id, msg.timestamp);
      break;
    }
    default:
      Log::error(LOG_TAG, fmt::format("Received invalid source state message, state: {}.", msg.state));
  }
}

}
