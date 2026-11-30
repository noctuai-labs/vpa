#include "nct_core/ml/tasks/intruder_detection/telemetry.hpp"

namespace nct::ml {
namespace {
constexpr std::string_view CONFIDENCE_FIELD_NAME = "detectionConfidence";
constexpr std::string_view BBOX_FIELD_NAME = "bbox";
constexpr std::string_view INTRUDERS_FIELD_NAME = "intruders";
constexpr std::string_view OTHERS_FIELD_NAME = "others";
}

nlohmann::json IntruderDetectionResultSerializer::to_json(const IntruderDetectionResult &item) const {
  auto json = nlohmann::json::object();

  json[CONFIDENCE_FIELD_NAME] = item.score;
  json[BBOX_FIELD_NAME] = relative_box_serializer_.to_json(item.bbox);

  return json;
}

IntruderDetectionResult IntruderDetectionResultSerializer::from_json(const nlohmann::json &json_object) const {
  return IntruderDetectionResult{json_object.at(CONFIDENCE_FIELD_NAME),
                                 relative_box_serializer_.from_json(json_object.at(BBOX_FIELD_NAME))};
}

nlohmann::json IntruderDetectionTelemetryValueSerializer::to_json(const IntruderDetectionTelemetry &item) const {
  auto json = nlohmann::json::object();
  auto intruders = nlohmann::json::array();
  auto others = nlohmann::json::array();

  for (const auto &intruder : item.intruder_detections) {
    intruders.push_back(detection_result_serializer_.to_json(intruder));
  }

  for (const auto &other : item.other_detections) {
    others.push_back(detection_result_serializer_.to_json(other));
  }

  json[INTRUDERS_FIELD_NAME] = intruders;
  json[OTHERS_FIELD_NAME] = others;

  return json;
}

IntruderDetectionTelemetry IntruderDetectionTelemetryValueSerializer::from_json(
    const nlohmann::json &json_object) const {
  IntruderDetectionTelemetry telemetry{};

  const auto intruders = json_object.at(INTRUDERS_FIELD_NAME);
  const auto others = json_object.at(OTHERS_FIELD_NAME);

  for (const auto &intruder : intruders) {
    telemetry.intruder_detections.push_back(detection_result_serializer_.from_json(intruder));
  }

  for (const auto &other : others) {
    telemetry.other_detections.push_back(detection_result_serializer_.from_json(other));
  }

  return telemetry;
}

}
