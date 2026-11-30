#include "nct_core/ml/tasks/fire_smoke/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view FIRE_CONFIDENCE = "fireConfidence";
constexpr std::string_view SMOKE_CONFIDENCE = "smokeConfidence";
constexpr std::string_view FIRE_STATUS = "fireStatus";
constexpr std::string_view SMOKE_STATUS = "smokeStatus";
constexpr std::string_view SUSPECTED_BOX = "suspectedBox";
}

nlohmann::json FireSmokeTelemetryValueSerializer::to_json(const FireSmokeTelemetry &item) const {
  auto json = nlohmann::json::object();

  json[FIRE_STATUS] = detection_status_serializer_.to_json(item.fire_status);
  json[SMOKE_STATUS] = detection_status_serializer_.to_json(item.smoke_status);
  json[FIRE_CONFIDENCE] = item.fire_score;
  json[SMOKE_CONFIDENCE] = item.smoke_score;
  json[SUSPECTED_BOX] = (item.suspected_box) ? relative_box_serializer_.to_json(*item.suspected_box) : nullptr;

  return json;
}

FireSmokeTelemetry FireSmokeTelemetryValueSerializer::from_json(const nlohmann::json &json) const {
  std::optional<RelativeBox> suspected_box;
  if (json.contains(SUSPECTED_BOX) && json.at(SUSPECTED_BOX) != nullptr) {
    suspected_box = relative_box_serializer_.from_json(json.at(SUSPECTED_BOX));
  }

  FireSmokeTelemetry fire_smoke_telemetry_value{
      detection_status_serializer_.from_json(json.at(FIRE_STATUS)), json.at(FIRE_CONFIDENCE),
      detection_status_serializer_.from_json(json.at(SMOKE_STATUS)), json.at(SMOKE_CONFIDENCE), suspected_box};

  return fire_smoke_telemetry_value;
}

}