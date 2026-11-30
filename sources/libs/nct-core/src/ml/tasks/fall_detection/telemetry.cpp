#include "nct_core/ml/tasks/fall_detection/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view PEOPLE_FIELD_NAME = "people";
constexpr std::string_view FALL_DETECTION_CONFIDENCE_FIELD_NAME = "fallConfidence";
constexpr std::string_view POSTURE_STATUS_FIELD_NAME = "posture";
}

NLOHMANN_JSON_SERIALIZE_ENUM(PostureStatus, {
                                                {PostureStatus::NOT_FALLEN, "NOT_FALLEN"},
                                                {PostureStatus::FALLEN, "FALLEN"},
                                            })

PostureStatus PostureStatusSerializer::from_json(const nlohmann::json &json) const {
  return json.get<PostureStatus>();
};

nlohmann::json PostureStatusSerializer::to_json(const PostureStatus &object) const { return object; };

nlohmann::json FallDetectionPersonSerializer::to_json(const FallDetectionPerson &item) const {
  auto json = detected_object_serializer_.to_json(item);

  json[FALL_DETECTION_CONFIDENCE_FIELD_NAME] = item.fall_confidence;
  json[POSTURE_STATUS_FIELD_NAME] = posture_status_serializer_.to_json(item.posture_status);

  return json;
}

FallDetectionPerson FallDetectionPersonSerializer::from_json(const nlohmann::json &json) const {
  const auto detected_object = detected_object_serializer_.from_json(json);
  const auto posture_status = posture_status_serializer_.from_json(json.at(POSTURE_STATUS_FIELD_NAME));
  const float fall_confidence = json.at(FALL_DETECTION_CONFIDENCE_FIELD_NAME);

  return FallDetectionPerson{detected_object, posture_status, fall_confidence};
}

nlohmann::json FallDetectionTelemetryValueSerializer::to_json(const FallDetectionTelemetry &item) const {
  auto json = nlohmann::json::object();
  auto people_array = nlohmann::json::array();

  for (const auto &detected_object : item.people) {
    people_array.push_back(fall_detection_person_serializer_.to_json(detected_object));
  }

  json[PEOPLE_FIELD_NAME] = people_array;

  return json;
}

FallDetectionTelemetry FallDetectionTelemetryValueSerializer::from_json(const nlohmann::json &json_object) const {
  auto json_array = json_object.at(PEOPLE_FIELD_NAME);

  std::vector<FallDetectionPerson> people;

  for (const auto &json : json_array) {
    people.emplace_back(fall_detection_person_serializer_.from_json(json));
  }

  return FallDetectionTelemetry{people};
}
}