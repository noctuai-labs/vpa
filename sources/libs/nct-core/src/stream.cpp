#include "nct_core/stream.hpp"

namespace nct {

namespace {
constexpr std::string_view USERNAME_FIELD = "username";
constexpr std::string_view PASSWORD_FIELD = "password";
constexpr std::string_view URI_FIELD = "uri";
constexpr std::string_view LATENCY_FIELD = "latencyMs";
constexpr std::string_view PROTOCOL_FIELD = "protocol";
constexpr std::string_view RECONNECT_INTERVAL_FIELD = "reconnectIntervalSec";
}

NLOHMANN_JSON_SERIALIZE_ENUM(RTSPStreamProtocol,
                             {{RTSPStreamProtocol::TCP, "TCP"}, {RTSPStreamProtocol::TCP_UDP, "TCP_UDP"}});

NLOHMANN_JSON_SERIALIZE_ENUM(StreamState, {{StreamState::CONNECTING, "CONNECTING"},
                                           {StreamState::CONNECTED, "CONNECTED"},
                                           {StreamState::NOT_FOUND, "NOT_FOUND"},
                                           {StreamState::CONNECTION_LOST, "CONNECTION_LOST"},
                                           {StreamState::REMOVED, "REMOVED"}});

StreamSettings StreamSettingsSerializer::from_json(const nlohmann::json &json) const {
  StreamSettings stream;

  stream.uri = json.at(URI_FIELD);

  if (json.contains(USERNAME_FIELD)) {
    stream.username = json.at(USERNAME_FIELD);
  }
  if (json.contains(PASSWORD_FIELD)) {
    stream.password = json.at(PASSWORD_FIELD);
  }
  if (json.contains(LATENCY_FIELD)) {
    stream.latency_ms = json.at(LATENCY_FIELD);
  }
  if (json.contains(RECONNECT_INTERVAL_FIELD)) {
    stream.reconnect_interval_sec = json.at(RECONNECT_INTERVAL_FIELD);
  }
  if (json.contains(PROTOCOL_FIELD)) {
    stream.rtsp_stream_protocol = json.at(PROTOCOL_FIELD).get<RTSPStreamProtocol>();
  }

  return stream;
}

nlohmann::json StreamSettingsSerializer::to_json(const StreamSettings &object) const {
  auto json = nlohmann::json();

  json[URI_FIELD] = object.uri;
  json[USERNAME_FIELD] = object.username;
  json[PASSWORD_FIELD] = object.password;
  json[LATENCY_FIELD] = object.latency_ms;
  json[RECONNECT_INTERVAL_FIELD] = object.reconnect_interval_sec;
  json[PROTOCOL_FIELD] = object.rtsp_stream_protocol;

  return json;
}

StreamState StreamStateSerializer::from_json(const nlohmann::json &json) const { return json.get<StreamState>(); }

nlohmann::json StreamStateSerializer::to_json(const StreamState &object) const { return object; }

}