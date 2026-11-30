#include "nct_settings/analytics.hpp"
#include <nct_core/serialization.hpp>

namespace nct::settings {

// Only for backward compatibility - will be removed later.
// We are moving from field names written in "PascalCase" towards "camelCase" naming. During transition time VPA API
// will be accepting both forms and prefer the new form.
namespace {
constexpr std::string_view FIRESMOKE_FIELD_NAME_OLD = "FireSmoke";
constexpr std::string_view TUNNEL_FIRESMOKE_FIELD_NAME_OLD = "FireSmokeTunnel";
constexpr std::string_view WILDFIRE_FIELD_NAME_OLD = "Wildfire";
constexpr std::string_view FLAREINSPECTION_FIELD_NAME_OLD = "FlareInspection";
constexpr std::string_view DETECTOR_FIELD_NAME_OLD = "Detector";
constexpr std::string_view FALLDETECTION_FIELD_NAME_OLD = "FallDetection";
constexpr std::string_view BED_EXIT_FIELD_NAME_OLD = "BedExit";
constexpr std::string_view PPE_FIELD_NAME_OLD = "PPE";
constexpr std::string_view INTRUDERDETECTION_FIELD_NAME_OLD = "IntruderDetection";
}

namespace {
constexpr std::string_view FIRESMOKE_FIELD_NAME = "fireSmoke";
constexpr std::string_view TUNNEL_FIRESMOKE_FIELD_NAME = "fireSmokeTunnel";
constexpr std::string_view WILDFIRE_FIELD_NAME = "wildfire";
constexpr std::string_view FLAREINSPECTION_FIELD_NAME = "flareInspection";
constexpr std::string_view DETECTOR_FIELD_NAME = "detector";
constexpr std::string_view FALLDETECTION_FIELD_NAME = "fallDetection";
constexpr std::string_view BED_EXIT_FIELD_NAME = "bedExit";
constexpr std::string_view PPE_FIELD_NAME = "ppe";
constexpr std::string_view INTRUDERDETECTION_FIELD_NAME = "intruderDetection";
}

namespace {
constexpr std::string_view STREAM_FIELD_NAME = "stream";
constexpr std::string_view ANALYTICS_FIELD_NAME = "analytics";
}

nlohmann::json StreamAnalyticsSerializer::to_json(const StreamAnalytics& item) const {
  auto json = nlohmann::json::object();

  if (item.fire_smoke) json[FIRESMOKE_FIELD_NAME] = fire_smoke_settings_serializer_.to_json(*item.fire_smoke);
  if (item.detector) json[DETECTOR_FIELD_NAME] = detector_settings_serializer_.to_json(*item.detector);
  if (item.fall_detection_cls)
    json[FALLDETECTION_FIELD_NAME] = fall_detection_settings_serializer_.to_json(*item.fall_detection_cls);
  if (item.bed_exit) json[BED_EXIT_FIELD_NAME] = bed_exit_settings_serializer_.to_json(*item.bed_exit);
  if (item.ppe) json[PPE_FIELD_NAME] = ppe_settings_serializer_.to_json(*item.ppe);
  if (item.flareinspection)
    json[FLAREINSPECTION_FIELD_NAME] = flareinspection_settings_serializer_.to_json(*item.flareinspection);
  if (item.wildfire) json[WILDFIRE_FIELD_NAME] = fire_smoke_settings_serializer_.to_json(*item.wildfire);
  if (item.tunnel_fire_smoke)
    json[TUNNEL_FIRESMOKE_FIELD_NAME] = fire_smoke_settings_serializer_.to_json(*item.tunnel_fire_smoke);
  if (item.intruderdetection)
    json[INTRUDERDETECTION_FIELD_NAME] = intruder_detection_settings_serializer_.to_json(*item.intruderdetection);

  return json;
}

StreamAnalytics StreamAnalyticsSerializer::from_json(const nlohmann::json& json_object) const {
  auto parsed = StreamAnalytics();

  // part that can be removed after the migration.
  if (json_object.contains(FIRESMOKE_FIELD_NAME_OLD))
    parsed.fire_smoke = fire_smoke_settings_serializer_.from_json(json_object.at(FIRESMOKE_FIELD_NAME_OLD));
  if (json_object.contains(DETECTOR_FIELD_NAME_OLD))
    parsed.detector = detector_settings_serializer_.from_json(json_object.at(DETECTOR_FIELD_NAME_OLD));
  if (json_object.contains(FALLDETECTION_FIELD_NAME_OLD))
    parsed.fall_detection_cls =
        fall_detection_settings_serializer_.from_json(json_object.at(FALLDETECTION_FIELD_NAME_OLD));
  if (json_object.contains(BED_EXIT_FIELD_NAME_OLD))
    parsed.bed_exit = bed_exit_settings_serializer_.from_json(json_object.at(BED_EXIT_FIELD_NAME_OLD));
  if (json_object.contains(PPE_FIELD_NAME_OLD))
    parsed.ppe = ppe_settings_serializer_.from_json(json_object.at(PPE_FIELD_NAME_OLD));
  if (json_object.contains(FLAREINSPECTION_FIELD_NAME_OLD))
    parsed.flareinspection =
        flareinspection_settings_serializer_.from_json(json_object.at(FLAREINSPECTION_FIELD_NAME_OLD));
  if (json_object.contains(WILDFIRE_FIELD_NAME_OLD))
    parsed.wildfire = fire_smoke_settings_serializer_.from_json(json_object.at(WILDFIRE_FIELD_NAME_OLD));
  if (json_object.contains(TUNNEL_FIRESMOKE_FIELD_NAME_OLD))
    parsed.tunnel_fire_smoke =
        fire_smoke_settings_serializer_.from_json(json_object.at(TUNNEL_FIRESMOKE_FIELD_NAME_OLD));
  if (json_object.contains(INTRUDERDETECTION_FIELD_NAME_OLD))
    parsed.intruderdetection =
        intruder_detection_settings_serializer_.from_json(json_object.at(INTRUDERDETECTION_FIELD_NAME_OLD));
  // end of part that can be removed after the migration.

  if (json_object.contains(FIRESMOKE_FIELD_NAME))
    parsed.fire_smoke = fire_smoke_settings_serializer_.from_json(json_object.at(FIRESMOKE_FIELD_NAME));
  if (json_object.contains(DETECTOR_FIELD_NAME))
    parsed.detector = detector_settings_serializer_.from_json(json_object.at(DETECTOR_FIELD_NAME));
  if (json_object.contains(FALLDETECTION_FIELD_NAME))
    parsed.fall_detection_cls = fall_detection_settings_serializer_.from_json(json_object.at(FALLDETECTION_FIELD_NAME));
  if (json_object.contains(BED_EXIT_FIELD_NAME))
    parsed.bed_exit = bed_exit_settings_serializer_.from_json(json_object.at(BED_EXIT_FIELD_NAME));
  if (json_object.contains(PPE_FIELD_NAME))
    parsed.ppe = ppe_settings_serializer_.from_json(json_object.at(PPE_FIELD_NAME));
  if (json_object.contains(FLAREINSPECTION_FIELD_NAME))
    parsed.flareinspection = flareinspection_settings_serializer_.from_json(json_object.at(FLAREINSPECTION_FIELD_NAME));
  if (json_object.contains(WILDFIRE_FIELD_NAME))
    parsed.wildfire = fire_smoke_settings_serializer_.from_json(json_object.at(WILDFIRE_FIELD_NAME));
  if (json_object.contains(TUNNEL_FIRESMOKE_FIELD_NAME))
    parsed.tunnel_fire_smoke = fire_smoke_settings_serializer_.from_json(json_object.at(TUNNEL_FIRESMOKE_FIELD_NAME));
  if (json_object.contains(INTRUDERDETECTION_FIELD_NAME))
    parsed.intruderdetection =
        intruder_detection_settings_serializer_.from_json(json_object.at(INTRUDERDETECTION_FIELD_NAME));

  return parsed;
}

AnalyzedStream AnalyzedStreamSerializer::from_json(const nlohmann::json& json) const {
  const auto stream = stream_settings_serializer_.from_json(json.at(STREAM_FIELD_NAME));
  const auto analytics = stream_analytics_serializer_.from_json(json.at(ANALYTICS_FIELD_NAME));

  return AnalyzedStream{stream, analytics};
}

nlohmann::json AnalyzedStreamSerializer::to_json(const AnalyzedStream& object) const {
  auto json = nlohmann::json::object();

  json[STREAM_FIELD_NAME] = stream_settings_serializer_.to_json(object.stream);
  json[ANALYTICS_FIELD_NAME] = stream_analytics_serializer_.to_json(object.analytics);

  return json;
}

AnalyzedStreams AnalyzedStreamsSerializer::from_json(const nlohmann::json& json) const {
  AnalyzedStreams analyzed_streams;

  for (const auto& [uuid, json_object] : json.items()) {
    analyzed_streams.insert(std::make_pair(uuid, analyzed_stream_serializer_.from_json(json_object)));
  }
  return analyzed_streams;
}

nlohmann::json AnalyzedStreamsSerializer::to_json(const AnalyzedStreams& analyzed_streams) const {
  auto json = nlohmann::json::object();

  for (const auto& [uuid, analyzed_stream] : analyzed_streams) {
    json[uuid] = analyzed_stream_serializer_.to_json(analyzed_stream);
  }
  return json;
}

}