#pragma once
#include "message.hpp"

#include <nct_core/app_info.hpp>
#include <nct_core/task.hpp>
#include <ostream>

namespace nct::communication {

struct Heartbeat {
  UUID app_id;
  StreamsEnabledAnalytics streams{};

  bool operator==(const Heartbeat &rhs) const { return std::tie(app_id, streams) == std::tie(rhs.app_id, rhs.streams); }

  bool operator!=(const Heartbeat &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const Heartbeat &heartbeat) {
    os << "appID: " << heartbeat.app_id << " streams: \n" << heartbeat.streams;
    return os;
  }
};

class HeartbeatSerializer : public Serializer<Heartbeat> {
 public:
  Heartbeat from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const Heartbeat &object) const override;

 private:
  StreamsEnabledAnalyticsSerializer streams_enabled_analytics_serializer_;
};

using HeartbeatMessage = Message<Heartbeat>;
using HeartbeatMessageSerializer = MessageSerializer<Heartbeat, HeartbeatSerializer>;

}