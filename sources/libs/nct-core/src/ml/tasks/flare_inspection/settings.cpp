#include "nct_core/ml/tasks/flare_inspection/settings.hpp"

namespace nct::ml {

const std::string FlareInspectionSettings::default_frame_id{"ENTIRE_FRAME_ID"};

namespace {
constexpr std::string_view FIRE_THRESHOLD_FIELD_NAME = "fireThreshold";
constexpr std::string_view SMOKE_THRESHOLD_FIELD_NAME = "smokeThreshold";
constexpr std::string_view MONITORING_ZONES_FIELD_NAME = "monitoringZones";
constexpr std::string_view ROI_RECTANGLE_FIELD_NAME = "roiRect";
}

nlohmann::json FlareInspectionSettingsSerializer::to_json(const FlareInspectionSettings &item) const {
  auto json = nlohmann::json();

  json[FIRE_THRESHOLD_FIELD_NAME] = item.fire_threshold;
  json[SMOKE_THRESHOLD_FIELD_NAME] = item.smoke_threshold;

  json[MONITORING_ZONES_FIELD_NAME] = nlohmann::json::object();
  for (const auto &[id, roi_rect] : item.monitoring_zones) {
    json[MONITORING_ZONES_FIELD_NAME][id][ROI_RECTANGLE_FIELD_NAME] = box_serializer_.to_json(roi_rect);
  }

  return json;
}

FlareInspectionSettings FlareInspectionSettingsSerializer::from_json(const nlohmann::json &json_object) const {
  using ZonesWithJsonType = std::unordered_map<std::string, nlohmann::json>;

  const float fire_threshold = json_object.at(FIRE_THRESHOLD_FIELD_NAME);
  const float smoke_threshold = json_object.at(SMOKE_THRESHOLD_FIELD_NAME);
  auto zones_with_json = json_object.at(MONITORING_ZONES_FIELD_NAME).get<ZonesWithJsonType>();
  FlareInspectionSettings::MonitoringZonesType zones_with_roi{};

  for (const auto &[id, roi_rect_json] : zones_with_json) {
    zones_with_roi[id] = box_serializer_.from_json(roi_rect_json.at(ROI_RECTANGLE_FIELD_NAME));
  }

  return FlareInspectionSettings(fire_threshold, smoke_threshold, zones_with_roi);
}

}
