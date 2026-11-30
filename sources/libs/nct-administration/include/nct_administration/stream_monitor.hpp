#pragma once

#include <nct_core/exceptions.hpp>
#include <nct_core/time.hpp>
#include <nct_core/utils/periodic_task.hpp>
#include <nct_settings/stream_timeouts.hpp>
#include <nct_communication/broker.hpp>

#include "exceptions.hpp"

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <mutex>

namespace nct::adm {

// This handles only state changes that are determined and found by time and needs to be "discovered" by hand.
// For events that are triggered from external sources (like `invalid credentials`) StreamSupervisor component
// needs to handle this case.
class StreamMonitorTask : public IPeriodicTaskWorkload {
  enum class StreamStatus { NOT_CONNECTED, CONNECTED, DISCONNECTED, NOT_FOUND };

  struct StreamState {
    datetime::Timestamp added_at;
    datetime::Timestamp changed_at;
    StreamStatus status = StreamStatus::NOT_CONNECTED;
    std::optional<datetime::Timestamp> last_seen;

    StreamState(const datetime::Timestamp& timestamp);
    bool operator==(const StreamState& rhs) const;
    bool operator!=(const StreamState& rhs) const;
  };

 public:
  explicit StreamMonitorTask(const settings::StreamTimeouts& timeouts);

  void ping_alive(const UUID& stream_uuid, const datetime::Timestamp& now = datetime::now());
  void register_stream(const UUID& stream_uuid, const datetime::Timestamp& now = datetime::now());
  void unregister_stream(const UUID& stream_uuid, const datetime::Timestamp& now = datetime::now());
  void reset_stream(const UUID& stream_uuid, const datetime::Timestamp& now = datetime::now());

  bool tick(datetime::Timestamp now) override;

 private:
  settings::StreamTimeouts timeouts_;
  std::recursive_mutex mutex_;
  communication::AppBroker& broker_;

  std::unordered_map<UUID, StreamState> streams_;

  void check_not_connected(const UUID& stream_uuid, StreamState& state, const datetime::Timestamp& now);
  void check_connected(const UUID& stream_uuid, StreamState& state, const datetime::Timestamp& now);
  void check_disconnected(const UUID& stream_uuid, StreamState& state, const datetime::Timestamp& now);

  static void update_status(const UUID& stream_uuid, StreamState& state, StreamStatus status,
                            const datetime::Timestamp& now);
};

}