#include "nct_core/ml/tasks/intruder_detection/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view THRESHOLD_FIELD_NAME = "intruderDetectionThreshold";
constexpr std::string_view THRESHOLD_ZONES_NAME = "inclusionZones";
}

nlohmann::json IntruderDetectionSettingsSerializer::to_json(const IntruderDetectionSettings &item) const {
  auto json = nlohmann::json();
  json[THRESHOLD_FIELD_NAME] = item.detection_threshold;
  json[THRESHOLD_ZONES_NAME] = multi_polygon_serializer_.to_json(item.inclusion_areas);

  return json;
}

IntruderDetectionSettings IntruderDetectionSettingsSerializer::from_json(const nlohmann::json &json_object) const {
  IntruderDetectionSettings settings;
  settings.detection_threshold = json_object.at(THRESHOLD_FIELD_NAME);
  settings.inclusion_areas = multi_polygon_serializer_.from_json(json_object.at(THRESHOLD_ZONES_NAME));

  return settings;
}

}