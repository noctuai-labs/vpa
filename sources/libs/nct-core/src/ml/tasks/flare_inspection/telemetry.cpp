#include "nct_core/ml/tasks/flare_inspection/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view FIRE_FIELD_NAME = "fire";
constexpr std::string_view SMOKE_FIELD_NAME = "smoke";
constexpr std::string_view STATUS_FIELD_NAME = "status";
constexpr std::string_view BOUNDING_BOX_FIELD_NAME = "bbox";
constexpr std::string_view CONFIDENCE_FIELD_NAME = "confidence";
constexpr std::string_view MONITORING_ZONES_FIELD_NAME = "monitoringZones";
}

nlohmann::json FlareInspectionTelemetryValueSerializer::to_json(const FlareInspectionTelemetry &item) const {
  auto json_with_ids = nlohmann::json::object();
  auto monitoring_zones_json = nlohmann::json::object();

  for (const auto &single_roi_telemetry : item) {
    json_with_ids[single_roi_telemetry.roi_id] = create_single_roi_telemetry(single_roi_telemetry);
  }

  monitoring_zones_json[MONITORING_ZONES_FIELD_NAME] = json_with_ids;

  return monitoring_zones_json;
}

FlareInspectionTelemetry FlareInspectionTelemetryValueSerializer::from_json(const nlohmann::json &json_object) const {
  return FlareInspectionTelemetry();
}

nlohmann::json FlareInspectionTelemetryValueSerializer::create_single_roi_telemetry(
    const FlareInspectionTelemetry::value_type &item) const {
  auto single_roi_json = nlohmann::json::object();

  single_roi_json[FIRE_FIELD_NAME] = create_fire_smoke_telemetry(item, FIRE_FIELD_NAME);
  single_roi_json[SMOKE_FIELD_NAME] = create_fire_smoke_telemetry(item, SMOKE_FIELD_NAME);

  return single_roi_json;
}

nlohmann::json FlareInspectionTelemetryValueSerializer::create_fire_smoke_telemetry(
    const FlareInspectionTelemetry::value_type &item, std::string_view fire_or_smoke) const {
  auto detection_json = nlohmann::json::object();

  if (FIRE_FIELD_NAME == fire_or_smoke) {
    detection_json[STATUS_FIELD_NAME] = detection_status_serializer_.to_json(item.fire_result.status);
    detection_json[CONFIDENCE_FIELD_NAME] = item.fire_result.score;
    if (item.fire_result.suspected_box.has_value()) {
      detection_json[BOUNDING_BOX_FIELD_NAME] = bbox_serializer_.to_json(*item.fire_result.suspected_box);
    } else {
      detection_json[BOUNDING_BOX_FIELD_NAME] = nullptr;
    }
  } else if (SMOKE_FIELD_NAME == fire_or_smoke) {
    detection_json[STATUS_FIELD_NAME] = detection_status_serializer_.to_json(item.smoke_result.status);
    detection_json[CONFIDENCE_FIELD_NAME] = item.smoke_result.score;
    if (item.smoke_result.suspected_box.has_value()) {
      detection_json[BOUNDING_BOX_FIELD_NAME] = bbox_serializer_.to_json(*item.smoke_result.suspected_box);
    } else {
      detection_json[BOUNDING_BOX_FIELD_NAME] = nullptr;
    }
  } else {
    throw std::logic_error(
        "JSONFlareinspectionTelemetryValueSerializer::create_fire_smoke_telemetry() -> incorrect fire or smoke label "
        "used");
  }

  return detection_json;
}

}