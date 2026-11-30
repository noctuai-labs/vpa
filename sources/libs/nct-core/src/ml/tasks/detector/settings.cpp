#include "nct_core/ml/tasks/detector/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view DETECTION_THRESHOLD_FIELD_NAME = "detectionThreshold";
constexpr std::string_view DETECTED_CLASSES_FIELD_NAME = "detectedClasses";

constexpr std::string_view ABSOLUTE_BOX_FIELD_NAME = "absoluteBbox";
constexpr std::string_view RELATIVE_BOX_FIELD_NAME = "bbox";
constexpr std::string_view OBJECT_LABEL_FIELD_NAME = "label";
constexpr std::string_view ID_FIELD_NAME = "id";
constexpr std::string_view DETECTION_CONFIDENCE_FIELD_NAME = "detectionConfidence";
}

std::unordered_set<ml::ObjectLabel> DetectedClassesSerializer::from_json(const nlohmann::json &content) const {
  auto result = std::unordered_set<ml::ObjectLabel>();
  for (const auto &item : content) {
    result.insert(object_label_serializer_.from_json(item));
  }
  return result;
}

nlohmann::json DetectedClassesSerializer::to_json(const std::unordered_set<ml::ObjectLabel> &detected_classes) const {
  auto json_array = nlohmann::json::array();

  for (const auto &detected_class : detected_classes) {
    json_array.push_back(object_label_serializer_.to_json(detected_class));
  }

  return json_array;
}

nlohmann::json DetectorSettingsSerializer::to_json(const DetectorSettings &item) const {
  auto json = nlohmann::json();
  json[DETECTION_THRESHOLD_FIELD_NAME] = item.detection_threshold;
  json[DETECTED_CLASSES_FIELD_NAME] = detected_classes_serializer_.to_json(item.detected_classes);

  return json;
}

DetectorSettings DetectorSettingsSerializer::from_json(const nlohmann::json &json_object) const {
  DetectorSettings settings;

  settings.detection_threshold = json_object.at(DETECTION_THRESHOLD_FIELD_NAME);
  settings.detected_classes = detected_classes_serializer_.from_json(json_object.at(DETECTED_CLASSES_FIELD_NAME));

  return settings;
}

}