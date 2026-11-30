#include "nct_core/ml/telemetry.hpp"
#include "nct_core/ml/tasks/appearance_anomaly/telemetry.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view STREAM_ID_FIELD_NAME = "streamID";
constexpr std::string_view APP_ID_FIELD_NAME = "appID";
constexpr std::string_view TIMESTAMP_FIELD_NAME = "timestamp";
constexpr std::string_view ANALYTICS_FIELD_NAME = "analytics";

constexpr std::string_view FIRESMOKE_ANALYTICS_FIELD_NAME = "firesmoke";
constexpr std::string_view DETECTOR_ANALYTICS_FIELD_NAME = "detector";
constexpr std::string_view FALLDETECTION_ANALYTICS_FIELD_NAME = "falldetection";
constexpr std::string_view BED_EXIT_ANALYTICS_FIELD_NAME = "bedExit";
constexpr std::string_view PPE_ANALYTICS_FIELD_NAME = "ppe";
constexpr std::string_view WILDFIRE_ANALYTICS_FIELD_NAME = "wildfire";
constexpr std::string_view FLAREINSPECTION_ANALYTICS_FIELD_NAME = "flareinspection";
constexpr std::string_view INTRUDERDETECTION_ANALYTICS_FIELD_NAME = "intruderDetection";
constexpr std::string_view TUNNEL_FIRESMOKE_ANALYTICS_FIELD_NAME = "tunnelFiresmoke";
constexpr std::string_view RESOLUTION_FIELD_NAME = "resolution";
}

template <typename ItemT, typename SerializerT>
nlohmann::json add_optional_item(const std::optional<ItemT>& item, const SerializerT& serializer) {
  if (item.has_value()) {
    return serializer.to_json(*item);
  } else {
    return nullptr;
  }
}

template <typename T>
std::optional<T> parse_optional_field(const nlohmann::json& parent_obj, const std::string_view& field_name,
                                      const Serializer<T>& serializer) {
  if (parent_obj.contains(field_name) && !parent_obj.at(field_name).is_null()) {
    return serializer.from_json(parent_obj.at(field_name));
  } else {
    return std::nullopt;
  }
}
TelemetryAnalytics TelemetryAnalyticsSerializer::from_json(const nlohmann::json& json) const {
  TelemetryAnalytics analytics;

  analytics.fire_smoke =
      parse_optional_field(json, FIRESMOKE_ANALYTICS_FIELD_NAME, fire_smoke_telemetry_item_serializer_);
  analytics.detector = parse_optional_field(json, DETECTOR_ANALYTICS_FIELD_NAME, detector_telemetry_item_serializer_);
  analytics.fall_detection =
      parse_optional_field(json, FALLDETECTION_ANALYTICS_FIELD_NAME, fall_detection_telemetry_item_serializer_);
  analytics.bed_exit = parse_optional_field(json, BED_EXIT_ANALYTICS_FIELD_NAME, bed_exit_telemetry_item_serializer_);
  analytics.ppe = parse_optional_field(json, PPE_ANALYTICS_FIELD_NAME, ppe_telemetry_item_serializer_);
  analytics.wildfire = parse_optional_field(json, WILDFIRE_ANALYTICS_FIELD_NAME, wildfire_telemetry_item_serializer_);
  analytics.tunnel_firesmoke =
      parse_optional_field(json, TUNNEL_FIRESMOKE_ANALYTICS_FIELD_NAME, tunnel_firesmoke_telemetry_item_serializer_);
  analytics.flareinspection =
      parse_optional_field(json, FLAREINSPECTION_ANALYTICS_FIELD_NAME, flare_inspection_telemetry_item_serializer_);
  analytics.intruder_detection =
      parse_optional_field(json, INTRUDERDETECTION_ANALYTICS_FIELD_NAME, intruder_detection_telemetry_item_serializer_);

  return analytics;
}

nlohmann::json TelemetryAnalyticsSerializer::to_json(const TelemetryAnalytics& object) const {
  auto json = nlohmann::json::object();

  json[FIRESMOKE_ANALYTICS_FIELD_NAME] = add_optional_item(object.fire_smoke, fire_smoke_telemetry_item_serializer_);
  json[DETECTOR_ANALYTICS_FIELD_NAME] = add_optional_item(object.detector, detector_telemetry_item_serializer_);
  json[FALLDETECTION_ANALYTICS_FIELD_NAME] =
      add_optional_item(object.fall_detection, fall_detection_telemetry_item_serializer_);
  json[BED_EXIT_ANALYTICS_FIELD_NAME] = add_optional_item(object.bed_exit, bed_exit_telemetry_item_serializer_);
  json[PPE_ANALYTICS_FIELD_NAME] = add_optional_item(object.ppe, ppe_telemetry_item_serializer_);
  json[WILDFIRE_ANALYTICS_FIELD_NAME] = add_optional_item(object.wildfire, wildfire_telemetry_item_serializer_);
  json[TUNNEL_FIRESMOKE_ANALYTICS_FIELD_NAME] =
      add_optional_item(object.tunnel_firesmoke, tunnel_firesmoke_telemetry_item_serializer_);
  json[FLAREINSPECTION_ANALYTICS_FIELD_NAME] =
      add_optional_item(object.flareinspection, flare_inspection_telemetry_item_serializer_);
  json[INTRUDERDETECTION_ANALYTICS_FIELD_NAME] =
      add_optional_item(object.intruder_detection, intruder_detection_telemetry_item_serializer_);

  return json;
}

Telemetry TelemetrySerializer::from_json(const nlohmann::json& json) const {
  Telemetry telemetry;
  telemetry.stream_id = json.at(STREAM_ID_FIELD_NAME);
  telemetry.app_id = json.at(APP_ID_FIELD_NAME);
  telemetry.timestamp = timestamp_serializer_.from_json(json.at(TIMESTAMP_FIELD_NAME));
  telemetry.resolution = resolution_serializer_.from_json(json.at(RESOLUTION_FIELD_NAME));
  telemetry.analytics = analytics_serializer_.from_json(json.at(ANALYTICS_FIELD_NAME));

  return telemetry;
}

nlohmann::json TelemetrySerializer::to_json(const Telemetry& object) const {
  auto json = nlohmann::json::object();

  json[STREAM_ID_FIELD_NAME] = object.stream_id;
  json[APP_ID_FIELD_NAME] = object.app_id;
  json[TIMESTAMP_FIELD_NAME] = timestamp_serializer_.to_json(object.timestamp);
  json[ANALYTICS_FIELD_NAME] = analytics_serializer_.to_json(object.analytics);
  json[RESOLUTION_FIELD_NAME] = resolution_serializer_.to_json(object.resolution);

  return json;
}

}