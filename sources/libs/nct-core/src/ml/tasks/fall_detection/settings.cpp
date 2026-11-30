#include "nct_core/ml/tasks/fall_detection/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view FALL_THRESHOLD_FIELD_NAME = "fallThreshold";
constexpr std::string_view DETECTOR_THRESHOLD_NAME = "detectionThreshold";
constexpr std::string_view EXCLUSION_AREAS_NAME = "exclusionZones";
constexpr std::string_view INCLUSION_AREAS_NAME = "inclusionZones";
}

FallDetectionSettings FallDetectionSettingsSerializer::from_json(const nlohmann::json& json_object) const {
  FallDetectionSettings settings;

  settings.fall_threshold = json_object.at(FALL_THRESHOLD_FIELD_NAME);
  settings.detector_threshold = json_object.at(DETECTOR_THRESHOLD_NAME);

  if (json_object.contains(EXCLUSION_AREAS_NAME) && !json_object.at(EXCLUSION_AREAS_NAME).is_null()) {
    settings.excluded_areas = multi_polygon_serializer_.from_json(json_object.at(EXCLUSION_AREAS_NAME));
  }

  if (json_object.contains(INCLUSION_AREAS_NAME) && !json_object.at(INCLUSION_AREAS_NAME).is_null()) {
    settings.inclusion_areas = multi_polygon_serializer_.from_json(json_object.at(INCLUSION_AREAS_NAME));
  }

  return settings;
}

nlohmann::json FallDetectionSettingsSerializer::to_json(const FallDetectionSettings& item) const {
  auto json = nlohmann::json();

  json[FALL_THRESHOLD_FIELD_NAME] = item.fall_threshold;
  json[DETECTOR_THRESHOLD_NAME] = item.detector_threshold;

  if (item.excluded_areas.has_value()) {
    json[EXCLUSION_AREAS_NAME] = multi_polygon_serializer_.to_json(item.excluded_areas.value());
  } else {
    json[EXCLUSION_AREAS_NAME] = nullptr;
  }

  if (item.inclusion_areas.has_value()) {
    json[INCLUSION_AREAS_NAME] = multi_polygon_serializer_.to_json(item.inclusion_areas.value());
  } else {
    json[INCLUSION_AREAS_NAME] = nullptr;
  }

  return json;
}

}