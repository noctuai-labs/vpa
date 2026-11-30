#include "nct_core/ml/tasks/bed_exit/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view BED_THRESHOLD_FIELD_NAME = "bedDetectionThreshold";
constexpr std::string_view PERSON_THRESHOLD_FIELD_NAME = "personDetectionThreshold";
constexpr std::string_view HEAD_THRESHOLD_FIELD_NAME = "headDetectionThreshold";
constexpr std::string_view EXCLUSION_AREAS_NAME = "exclusionZones";
constexpr std::string_view INCLUSION_AREAS_NAME = "inclusionZones";
}

nlohmann::json BedExitSettingsSerializer::to_json(const BedExitSettings &item) const {
  auto json = nlohmann::json::object();
  json[BED_THRESHOLD_FIELD_NAME] = item.bed_threshold;
  json[PERSON_THRESHOLD_FIELD_NAME] = item.person_threshold;
  json[HEAD_THRESHOLD_FIELD_NAME] = item.head_threshold;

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

BedExitSettings BedExitSettingsSerializer::from_json(const nlohmann::json &json_object) const {
  BedExitSettings settings;
  settings.person_threshold = json_object.at(PERSON_THRESHOLD_FIELD_NAME);
  settings.bed_threshold = json_object.at(BED_THRESHOLD_FIELD_NAME);
  settings.head_threshold = json_object.at(HEAD_THRESHOLD_FIELD_NAME);

  if (json_object.contains(EXCLUSION_AREAS_NAME) && !json_object.at(EXCLUSION_AREAS_NAME).is_null()) {
    settings.excluded_areas = multi_polygon_serializer_.from_json(json_object.at(EXCLUSION_AREAS_NAME));
  }

  if (json_object.contains(INCLUSION_AREAS_NAME) && !json_object.at(INCLUSION_AREAS_NAME).is_null()) {
    settings.inclusion_areas = multi_polygon_serializer_.from_json(json_object.at(INCLUSION_AREAS_NAME));
  }

  return settings;
}

}