#include "nct_core/ml/common/detected_object.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view ABSOLUTE_BOX_FIELD_NAME = "absoluteBbox";
constexpr std::string_view RELATIVE_BOX_FIELD_NAME = "bbox";
constexpr std::string_view OBJECT_LABEL_FIELD_NAME = "label";
constexpr std::string_view ID_FIELD_NAME = "id";
constexpr std::string_view DETECTION_CONFIDENCE_FIELD_NAME = "detectionConfidence";
}

DetectedObject DetectedObjectSerializer::from_json(const nlohmann::json &json) const {
  const auto absolute_box = absolute_box_serializer_.from_json(json.at(ABSOLUTE_BOX_FIELD_NAME));
  const auto relative_box = relative_box_serializer_.from_json(json.at(RELATIVE_BOX_FIELD_NAME));
  const auto obj_label = object_label_serializer_.from_json(json.at(OBJECT_LABEL_FIELD_NAME));
  const uint64_t id = json.at(ID_FIELD_NAME);
  const float confidence = json.at(DETECTION_CONFIDENCE_FIELD_NAME);

  return DetectedObject{id, obj_label, confidence, absolute_box, relative_box};
}

nlohmann::json DetectedObjectSerializer::to_json(const DetectedObject &object) const {
  auto json = nlohmann::json::object();

  json[ABSOLUTE_BOX_FIELD_NAME] = absolute_box_serializer_.to_json(object.absolute_box);
  json[RELATIVE_BOX_FIELD_NAME] = relative_box_serializer_.to_json(object.relative_box);
  json[OBJECT_LABEL_FIELD_NAME] = object_label_serializer_.to_json(object.label);
  json[ID_FIELD_NAME] = object.id;
  json[DETECTION_CONFIDENCE_FIELD_NAME] = object.confidence;

  return json;
}
}