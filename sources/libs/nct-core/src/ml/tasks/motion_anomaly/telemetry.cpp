#include "nct_core/ml/tasks/motion_anomaly/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view ANOMALY_STATUS_FIELD_NAME = "anomalyStatus";
constexpr std::string_view ANOMALY_CONFIDENCE_FIELD_NAME = "anomalyConfidence";
}

MotionAnomalyObject MotionAnomalyObjectSerializer::from_json(const nlohmann::json& json) const {
  const auto detection = detected_object_serializer_.from_json(json);
  const auto status = detection_status_serializer_.from_json(json.at(ANOMALY_STATUS_FIELD_NAME));
  const float score = json.at(ANOMALY_CONFIDENCE_FIELD_NAME);

  return MotionAnomalyObject{detection, status, score};
}

nlohmann::json MotionAnomalyObjectSerializer::to_json(const MotionAnomalyObject& object) const {
  auto json = detected_object_serializer_.to_json(object);

  json[ANOMALY_CONFIDENCE_FIELD_NAME] = object.score;
  json[ANOMALY_STATUS_FIELD_NAME] = detection_status_serializer_.to_json(object.status);

  return json;
}

MotionAnomalyTelemetry MotionAnomalyTelemetrySerializer::from_json(const nlohmann::json& json) const {
  MotionAnomalyTelemetry result;

  std::for_each(json.begin(), json.end(), [this, &result](const auto& json_item) {
    result.push_back(appearance_anomaly_object_serializer_.from_json(json_item));
  });

  return result;
}

nlohmann::json MotionAnomalyTelemetrySerializer::to_json(const MotionAnomalyTelemetry& object) const {
  auto array = nlohmann::json::array();

  std::for_each(object.begin(), object.end(), [&array, this](const auto& item) {
    array.push_back(appearance_anomaly_object_serializer_.to_json(item));
  });

  return array;
}
}