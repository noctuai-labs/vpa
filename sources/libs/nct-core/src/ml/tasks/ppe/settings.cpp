#include "nct_core/ml/tasks/ppe/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view PERSON_DETECTION_THREHOLD_FIELD_NAME = "personDetectionThreshold";
constexpr std::string_view HAT_THRESHOLD_FIELD_NAME = "hatThreshold";
constexpr std::string_view VEST_THRESHOLD_FIELD_NAME = "vestThreshold";
constexpr std::string_view EXCLUSION_AREAS_NAME = "exclusionZones";
constexpr std::string_view INCLUSION_AREAS_NAME = "inclusionZones";
}

nlohmann::json PPESettingsSerializer::to_json(const PPESettings &item) const {
  auto json = nlohmann::json();
  json[PERSON_DETECTION_THREHOLD_FIELD_NAME] = item.person_detection_threshold;
  json[HAT_THRESHOLD_FIELD_NAME] = item.hat_threshold;
  json[VEST_THRESHOLD_FIELD_NAME] = item.vest_threshold;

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

PPESettings PPESettingsSerializer::from_json(const nlohmann::json &json_object) const {
  PPESettings settings;
  settings.person_detection_threshold = json_object.at(PERSON_DETECTION_THREHOLD_FIELD_NAME);
  settings.vest_threshold = json_object.at(VEST_THRESHOLD_FIELD_NAME);
  settings.hat_threshold = json_object.at(HAT_THRESHOLD_FIELD_NAME);

  if (json_object.contains(EXCLUSION_AREAS_NAME) && !json_object.at(EXCLUSION_AREAS_NAME).is_null()) {
    settings.excluded_areas = multi_polygon_serializer_.from_json(json_object.at(EXCLUSION_AREAS_NAME));
  }

  if (json_object.contains(INCLUSION_AREAS_NAME) && !json_object.at(INCLUSION_AREAS_NAME).is_null()) {
    settings.inclusion_areas = multi_polygon_serializer_.from_json(json_object.at(INCLUSION_AREAS_NAME));
  }

  return settings;
}

}