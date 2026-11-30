#include "nct_core/ml/tasks/wildfire/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view SMOKE_CONFIDENCE_FIELD_NAME = "smokeConfidence";
constexpr std::string_view SMOKE_STATUS_FIELD_NAME = "smokeStatus";
constexpr std::string_view BBOX_FIELD_NAME = "bbox";

constexpr std::string_view MAX_SMOKE_CONFIDENCE_FIELD_NAME = "maxSmokeConfidence";
constexpr std::string_view SUSPECTED_BOX_FIELD_NAME = "suspectedBox";
constexpr std::string_view CELLS_FIELD_NAME = "cells";
}

WildfireCellResult WildfireCellResultSerializer::from_json(const nlohmann::json& json) const {
  return WildfireCellResult{GridIdx{0, 0}, json.at(SMOKE_CONFIDENCE_FIELD_NAME),
                            detection_status_serializer_.from_json(json.at(SMOKE_STATUS_FIELD_NAME)),
                            relative_box_serializer_.from_json(json.at(BBOX_FIELD_NAME))};
}

nlohmann::json WildfireCellResultSerializer::to_json(const WildfireCellResult& object) const {
  auto json = nlohmann::json::object();

  json[SMOKE_CONFIDENCE_FIELD_NAME] = object.smoke_confidence;
  json[SMOKE_STATUS_FIELD_NAME] = detection_status_serializer_.to_json(object.smoke_status);
  json[BBOX_FIELD_NAME] = relative_box_serializer_.to_json(object.box);

  return json;
}

WildfireGridResult WildfireGridResultSerializer::from_json(const nlohmann::json& json) const {
  std::optional<RelativeBox> suspected_box;
  if (json.contains(SUSPECTED_BOX_FIELD_NAME) && json.at(SUSPECTED_BOX_FIELD_NAME) != nullptr) {
    suspected_box = relative_box_serializer_.from_json(json.at(SUSPECTED_BOX_FIELD_NAME));
  }

  const auto& json_cells = json.at(CELLS_FIELD_NAME);
  std::vector<WildfireCellResult> cells;
  std::for_each(json_cells.begin(), json_cells.end(), [this, &cells](const auto& json_cell) {
    cells.emplace_back(wildfire_cell_result_serializer_.from_json(json_cell));
  });

  return WildfireGridResult{json.at(MAX_SMOKE_CONFIDENCE_FIELD_NAME),
                            detection_status_serializer_.from_json(json.at(SMOKE_STATUS_FIELD_NAME)), suspected_box,
                            cells};
}

nlohmann::json WildfireGridResultSerializer::to_json(const WildfireGridResult& object) const {
  auto json = nlohmann::json::object();

  json[MAX_SMOKE_CONFIDENCE_FIELD_NAME] = object.max_confidence;
  json[SMOKE_STATUS_FIELD_NAME] = detection_status_serializer_.to_json(object.smoke_status);

  if (object.suspected_box) {
    json[SUSPECTED_BOX_FIELD_NAME] = relative_box_serializer_.to_json(*object.suspected_box);
  } else {
    json[SUSPECTED_BOX_FIELD_NAME] = nullptr;
  }

  json[CELLS_FIELD_NAME] = nlohmann::json::array();
  auto& cells_json = json[CELLS_FIELD_NAME];

  std::for_each(object.cells.begin(), object.cells.end(), [&cells_json, this](const auto& cell_result) {
    cells_json.push_back(wildfire_cell_result_serializer_.to_json(cell_result));
  });

  return json;
}

}