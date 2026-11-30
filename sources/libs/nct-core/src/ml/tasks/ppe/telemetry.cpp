#include "nct_core/ml/tasks/ppe/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view STATUS_FIELD_NAME = "status";
constexpr std::string_view CONFIDENCE_FIELD_NAME = "detectionConfidence";
constexpr std::string_view PEOPLE_FIELD_NAME = "people";
constexpr std::string_view ID_FIELD_NAME = "id";
constexpr std::string_view VEST_FIELD_NAME = "vest";
constexpr std::string_view HARD_HAT_FIELD_NAME = "hardHat";
}

PPEItem PPEItemSerializer::from_json(const nlohmann::json &json) const {
  PPEItem item{detection_status_serializer_.from_json(json.at(STATUS_FIELD_NAME)), json.at(CONFIDENCE_FIELD_NAME)};

  return item;
}

nlohmann::json PPEItemSerializer::to_json(const PPEItem &object) const {
  auto json = nlohmann::json::object();

  json[STATUS_FIELD_NAME] = detection_status_serializer_.to_json(object.status);
  json[CONFIDENCE_FIELD_NAME] = object.detection_confidence;

  return json;
}

nlohmann::json PPEPersonSerializer::to_json(const PPEPerson &ppe_person) const {
  auto json = detected_object_serializer_.to_json(ppe_person);

  json[HARD_HAT_FIELD_NAME] = ppe_item_serializer_.to_json(ppe_person.hard_hat);
  json[VEST_FIELD_NAME] = ppe_item_serializer_.to_json(ppe_person.vest);

  return json;
}

PPEPerson PPEPersonSerializer::from_json(const nlohmann::json &json) const {
  const auto detected_object = detected_object_serializer_.from_json(json);
  const auto hard_hat = ppe_item_serializer_.from_json(json.at(HARD_HAT_FIELD_NAME));
  const auto vest = ppe_item_serializer_.from_json(json.at(VEST_FIELD_NAME));

  return PPEPerson{detected_object, hard_hat, vest};
}

nlohmann::json PPETelemetryValueSerializer::to_json(const PPETelemetry &item) const {
  auto json = nlohmann::json::object();
  auto people_array = nlohmann::json::array();

  for (const auto &detected_object : item.people) {
    people_array.push_back(ppe_person_seializer_.to_json(detected_object));
  }

  json[PEOPLE_FIELD_NAME] = people_array;

  return json;
}

PPETelemetry PPETelemetryValueSerializer::from_json(const nlohmann::json &json_object) const {
  auto json_array = json_object.at(PEOPLE_FIELD_NAME);

  std::vector<PPEPerson> people;

  for (const auto &json : json_array) {
    people.emplace_back(ppe_person_seializer_.from_json(json));
  }

  return PPETelemetry{people};
}

}
