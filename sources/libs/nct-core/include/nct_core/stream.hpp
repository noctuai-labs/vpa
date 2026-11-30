#pragma once

#include "nct_core/serialization.hpp"

#include <magic_enum.hpp>

#include <tuple>
#include <string>
#include <cstdint>

namespace nct {

enum class StreamState { CONNECTING, CONNECTED, REMOVED, NOT_FOUND, CONNECTION_LOST };
enum class RTSPStreamProtocol { TCP, TCP_UDP };

struct StreamSettings {
  std::string uri;
  std::string username;
  std::string password;
  RTSPStreamProtocol rtsp_stream_protocol = RTSPStreamProtocol::TCP_UDP;
  uint32_t latency_ms = 500;
  uint32_t reconnect_interval_sec = 10;

  bool has_credentials() const { return !(username.empty() || password.empty()); }

  bool operator==(const StreamSettings &rhs) const {
    return std::tie(uri, username, password, latency_ms, rtsp_stream_protocol, rtsp_stream_protocol,
                    reconnect_interval_sec) == std::tie(rhs.uri, rhs.username, rhs.password, rhs.latency_ms,
                                                        rhs.rtsp_stream_protocol, rhs.rtsp_stream_protocol,
                                                        rhs.reconnect_interval_sec);
  }

  bool operator!=(const StreamSettings &rhs) const { return !(rhs == *this); }

  bool are_essential_info_equal(const StreamSettings &rhs) const {
    return std::tie(uri, username, password, latency_ms, rtsp_stream_protocol, rtsp_stream_protocol,
                    reconnect_interval_sec) == std::tie(rhs.uri, rhs.username, rhs.password, rhs.latency_ms,
                                                        rhs.rtsp_stream_protocol, rhs.rtsp_stream_protocol,
                                                        rhs.reconnect_interval_sec);
  }

  friend std::ostream &operator<<(std::ostream &os, const StreamSettings &stream) {
    os << "uri: " << stream.uri << " rtsp_stream_protocol: " << magic_enum::enum_name(stream.rtsp_stream_protocol)
       << " latency_ms: " << stream.latency_ms << " reconnect_interval_sec: " << stream.reconnect_interval_sec;
    return os;
  }
};

class StreamSettingsSerializer : public Serializer<StreamSettings> {
 public:
  StreamSettings from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const StreamSettings &object) const override;
};

class StreamStateSerializer : public Serializer<StreamState> {
 public:
  StreamState from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const StreamState &object) const override;
};
}