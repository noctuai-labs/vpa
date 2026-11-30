#include "nct_core/ml/tasks/bed_exit/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view BEDS_FIELD_NAME = "beds";
constexpr std::string_view PEOPLE_FIELD_NAME = "people";
constexpr std::string_view HEADS_FIELD_NAME = "heads";
}

nlohmann::json BedExitTelemetryValueSerializer::to_json(const BedExitTelemetry &item) const {
  auto json = nlohmann::json::object();

  auto heads_array = nlohmann::json::array();
  auto people_array = nlohmann::json::array();
  auto beds_array = nlohmann::json::array();

  for (const auto &head : item.heads) {
    heads_array.push_back(detected_object_serializer_.to_json(head));
  }

  for (const auto &bed : item.beds) {
    beds_array.push_back(detected_object_serializer_.to_json(bed));
  }

  for (const auto &person : item.people) {
    people_array.push_back(detected_object_serializer_.to_json(person));
  }

  json[BEDS_FIELD_NAME] = beds_array;
  json[PEOPLE_FIELD_NAME] = people_array;
  json[HEADS_FIELD_NAME] = heads_array;

  return json;
}

BedExitTelemetry BedExitTelemetryValueSerializer::from_json(const nlohmann::json &json_object) const {
  BedExitTelemetry telemetry;

  for (const auto &person : json_object.at(PEOPLE_FIELD_NAME)) {
    telemetry.people.emplace_back(detected_object_serializer_.from_json(person));
  }

  for (const auto &bed : json_object.at(BEDS_FIELD_NAME)) {
    telemetry.beds.emplace_back(detected_object_serializer_.from_json(bed));
  }

  for (const auto &head : json_object.at(HEADS_FIELD_NAME)) {
    telemetry.heads.emplace_back(detected_object_serializer_.from_json(head));
  }

  return telemetry;
}
}