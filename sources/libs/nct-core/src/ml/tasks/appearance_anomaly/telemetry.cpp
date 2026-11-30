#include "nct_core/ml/tasks/appearance_anomaly/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view ANOMALY_STATUS_FIELD_NAME = "anomalyStatus";
constexpr std::string_view ANOMALY_CONFIDENCE_FIELD_NAME = "anomalyConfidence";
}

AppearanceAnomalyObject AppearanceAnomalyObjectSerializer::from_json(const nlohmann::json& json) const {
  const auto detection = detected_object_serializer_.from_json(json);
  const auto status = detection_status_serializer_.from_json(json.at(ANOMALY_STATUS_FIELD_NAME));
  const float score = json.at(ANOMALY_CONFIDENCE_FIELD_NAME);

  return AppearanceAnomalyObject{detection, status, score};
}

nlohmann::json AppearanceAnomalyObjectSerializer::to_json(const AppearanceAnomalyObject& object) const {
  auto json = detected_object_serializer_.to_json(object);

  json[ANOMALY_CONFIDENCE_FIELD_NAME] = object.score;
  json[ANOMALY_STATUS_FIELD_NAME] = detection_status_serializer_.to_json(object.status);

  return json;
}

AppearanceAnomalyTelemetry AppearanceAnomalyTelemetrySerializer::from_json(const nlohmann::json& json) const {
  AppearanceAnomalyTelemetry result;

  std::for_each(json.begin(), json.end(), [this, &result](const auto& json_item) {
    result.push_back(appearance_anomaly_object_serializer_.from_json(json_item));
  });

  return result;
}

nlohmann::json AppearanceAnomalyTelemetrySerializer::to_json(const AppearanceAnomalyTelemetry& object) const {
  auto array = nlohmann::json::array();

  std::for_each(object.begin(), object.end(), [&array, this](const auto& item) {
    array.push_back(appearance_anomaly_object_serializer_.to_json(item));
  });

  return array;
}
}