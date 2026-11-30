#include "nct_communication/startup.hpp"

namespace nct::communication {

NLOHMANN_JSON_SERIALIZE_ENUM(AppState, {{AppState::INITIALIZING, "INITIALIZING"}, {AppState::READY, "READY"}});

constexpr std::string_view APP_ID_FIELD_NAME = "appID";
constexpr std::string_view MAX_STREAMS_FIELD_NAME = "maxStreams";
constexpr std::string_view STATE_FIELD_NAME = "state";
constexpr std::string_view COMPUTE_FIELD_NAME = "compute";
constexpr std::string_view ANALYTIC_CAPS_FIELD_NAME = "analytics";

Startup StartupSerializer::from_json(const nlohmann::json &json) const {
  return Startup{json.at(APP_ID_FIELD_NAME), json.at(MAX_STREAMS_FIELD_NAME), json.at(STATE_FIELD_NAME),
                 analytics_serializer_.from_json(json.at(ANALYTIC_CAPS_FIELD_NAME))};
}

nlohmann::json StartupSerializer::to_json(const Startup &object) const {
  auto json = nlohmann::json::object();
  json[APP_ID_FIELD_NAME] = object.app_uuid;
  json[MAX_STREAMS_FIELD_NAME] = object.max_streams;
  json[STATE_FIELD_NAME] = object.state;
  json[COMPUTE_FIELD_NAME] = "gpu";
  json[ANALYTIC_CAPS_FIELD_NAME] = analytics_serializer_.to_json(object.analytics);
  return json;
}
}