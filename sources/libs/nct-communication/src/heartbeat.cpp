#include "nct_communication/heartbeat.hpp"

namespace nct::communication {

namespace {
constexpr std::string_view APP_UUID_FIELD_NAME = "appID";
constexpr std::string_view STREAMS_FIELD_NAME = "streams";
}

Heartbeat HeartbeatSerializer::from_json(const nlohmann::json &json) const {
  return Heartbeat{json.at(APP_UUID_FIELD_NAME),
                   streams_enabled_analytics_serializer_.from_json(json.at(STREAMS_FIELD_NAME))};
}

nlohmann::json HeartbeatSerializer::to_json(const Heartbeat &object) const {
  auto json = nlohmann::json();

  json[APP_UUID_FIELD_NAME] = object.app_id;
  json[STREAMS_FIELD_NAME] = streams_enabled_analytics_serializer_.to_json(object.streams);

  return json;
}

}