#include "nct_communication/analytics.hpp"

namespace nct::communication {

namespace {
constexpr std::string_view ACTION_FIELD_NAME = "action";
constexpr std::string_view STREAM_UUID_FIELD_NAME = "streamID";
constexpr std::string_view APP_UUID_FIELD_NAME = "appID";
constexpr std::string_view STREAM_FIELD_NAME = "stream";
constexpr std::string_view ANALYTICS_FIELD_NAME = "analytics";
constexpr std::string_view ANALYTICS_SETTINGS_FIELD_NAME = "analytics_settings";

}

NLOHMANN_JSON_SERIALIZE_ENUM(AnalyticAction, {{AnalyticAction::START, "START"},
                                              {AnalyticAction::STOP, "STOP"},
                                              {AnalyticAction::UPDATE, "UPDATE"}});

nlohmann::json AnalyticRequestSerializer::to_json(const AnalyticRequest &object) const {
  auto json = nlohmann::json::object();

  json[ACTION_FIELD_NAME] = object.action;
  json[STREAM_UUID_FIELD_NAME] = object.stream_uuid;
  if (object.app_uuid) json[APP_UUID_FIELD_NAME] = *(object.app_uuid);

  if (object.stream) {
    json[STREAM_FIELD_NAME] = stream_settings_serializer_.to_json(*object.stream);
  } else {
    json[STREAM_FIELD_NAME] = nullptr;
  }

  json[ANALYTICS_FIELD_NAME] = analytics_serializer_.to_json(object.tasks);

  if (object.settings) {
    json[ANALYTICS_SETTINGS_FIELD_NAME] = stream_analytics_settings_serialzier_.to_json(*object.settings);
  } else {
    json[ANALYTICS_SETTINGS_FIELD_NAME] = nullptr;
  }

  return json;
}

AnalyticRequest AnalyticRequestSerializer::from_json(const nlohmann::json &json) const {
  auto action = json.at(ACTION_FIELD_NAME).get<AnalyticAction>();
  UUID stream_id = json.at(STREAM_UUID_FIELD_NAME);
  auto tasks = analytics_serializer_.from_json(json.at(ANALYTICS_FIELD_NAME));

  std::optional<UUID> app_id;
  if (json.contains(APP_UUID_FIELD_NAME) && !json.at(APP_UUID_FIELD_NAME).is_null()) {
    app_id = json.at(APP_UUID_FIELD_NAME);
  }

  std::optional<StreamSettings> stream;
  if (json.contains(STREAM_FIELD_NAME) && !json.at(STREAM_FIELD_NAME).is_null()) {
    stream = stream_settings_serializer_.from_json(json.at(STREAM_FIELD_NAME));
  }

  std::optional<settings::StreamAnalytics> analytics_settings;
  if (json.contains(ANALYTICS_SETTINGS_FIELD_NAME) && !json.at(ANALYTICS_SETTINGS_FIELD_NAME).is_null()) {
    analytics_settings = stream_analytics_settings_serialzier_.from_json(json.at(ANALYTICS_SETTINGS_FIELD_NAME));
  }

  return AnalyticRequest{action, stream_id, tasks, app_id, stream, analytics_settings};
}

}