#pragma once
#include <string>
#include <nct_core/utils/periodic_task.hpp>
#include <nct_core/camera_info.hpp>
#include <nct_communication/broker.hpp>

#include "stream_monitor.hpp"
#include "exceptions.hpp"

namespace nct::adm {

class StreamSupervisor {
 public:
  explicit StreamSupervisor(const settings::StreamTimeouts& timeouts,
                            const datetime::Milliseconds tick_interval = datetime::Milliseconds(1000));
  ~StreamSupervisor();

  void ping_alive(const UUID& stream_uuid, const datetime::Timestamp& now = datetime::now());

 private:
  std::shared_ptr<StreamMonitorTask> stream_monitor_;
  std::unique_ptr<PeriodicTask> monitor_task_;
  communication::BrokerConnection source_status_connection_;

  void on_source_status_changed(const communication::SourceStatus& msg);

  void register_stream(const UUID& stream_uuid, const datetime::Timestamp& now = datetime::now());
  void unregister_stream(const UUID& stream_uuid, const datetime::Timestamp& now = datetime::now());
  void reset_stream(const UUID& stream_uuid, const datetime::Timestamp& now = datetime::now());
};
}