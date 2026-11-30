#include "nct_core/ml/tasks/detector/temeletry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view DETECTIONS_FIELD_NAME = "detections";
}

nlohmann::json DetectorTelemetryValueSerializer::to_json(const DetectorTelemetry &item) const {
  auto detections_array = nlohmann::json::array();
  auto json = nlohmann::json::object();

  for (const auto &detected_object : item.objects) {
    detections_array.push_back(detected_object_serializer_.to_json(detected_object));
  }

  json[DETECTIONS_FIELD_NAME] = detections_array;

  return json;
}

DetectorTelemetry DetectorTelemetryValueSerializer::from_json(const nlohmann::json &json_object) const {
  auto json_array = json_object.at(DETECTIONS_FIELD_NAME);

  std::vector<DetectedObject> objects;

  for (const auto &json : json_array) {
    objects.emplace_back(detected_object_serializer_.from_json(json));
  }

  return DetectorTelemetry{objects};
}
}