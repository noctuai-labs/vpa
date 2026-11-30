#pragma once

#include "telemetry/telemetry_item.hpp"

#include "tasks/ppe.hpp"
#include "tasks/bed_exit.hpp"
#include "tasks/detector.hpp"
#include "tasks/firesmoke.hpp"
#include "tasks/fall_detection.hpp"
#include "tasks/flareinspection.hpp"
#include "tasks/intruderdetection.hpp"
#include "tasks/wildfire.hpp"

#include <nct_core/utils/uuid.hpp>
#include <nct_core/time.hpp>
#include <nct_core/geometry/primitives.hpp>
#include <optional>

namespace nct::ml {

struct TelemetryAnalytics {
  std::optional<FireSmokeTelemetryItem> fire_smoke = std::nullopt;
  std::optional<DetectorTelemetryItem> detector = std::nullopt;
  std::optional<FallDetectionTelemetryItem> fall_detection = std::nullopt;
  std::optional<BedExitTelemetryItem> bed_exit = std::nullopt;
  std::optional<PPETelemetryItem> ppe = std::nullopt;
  std::optional<WildfireTelemetryItem> wildfire = std::nullopt;
  std::optional<FireSmokeTelemetryItem> tunnel_firesmoke = std::nullopt;
  std::optional<FlareInspectionTelemetryItem> flareinspection = std::nullopt;
  std::optional<IntruderDetectionTelemetryItem> intruder_detection = std::nullopt;

  bool operator==(const TelemetryAnalytics &rhs) const {
    return fire_smoke == rhs.fire_smoke && detector == rhs.detector && fall_detection == rhs.fall_detection &&
           wildfire == rhs.wildfire && tunnel_firesmoke == rhs.tunnel_firesmoke &&
           flareinspection == rhs.flareinspection && ppe == rhs.ppe && intruder_detection == rhs.intruder_detection;
  }
  bool operator!=(const TelemetryAnalytics &rhs) const { return !(rhs == *this); }
  bool empty() const { return (*this) == TelemetryAnalytics(); }

  void merge(const TelemetryAnalytics &rhs) {
    if (rhs.fire_smoke) fire_smoke = rhs.fire_smoke;
    if (rhs.detector) detector = rhs.detector;
    if (rhs.fall_detection) fall_detection = rhs.fall_detection;
    if (rhs.bed_exit) bed_exit = rhs.bed_exit;
    if (rhs.ppe) ppe = rhs.ppe;
    if (rhs.wildfire) wildfire = rhs.wildfire;
    if (rhs.tunnel_firesmoke) tunnel_firesmoke = rhs.tunnel_firesmoke;
    if (rhs.flareinspection) flareinspection = rhs.flareinspection;
    if (rhs.intruder_detection) intruder_detection = rhs.intruder_detection;
  }
};

struct Telemetry {
  UUID stream_id;
  UUID app_id;
  datetime::Timestamp timestamp;
  TelemetryAnalytics analytics;
  Resolution resolution;

  bool operator==(const Telemetry &rhs) const {
    return std::tie(stream_id, app_id, timestamp, analytics, resolution) ==
           std::tie(rhs.stream_id, rhs.app_id, rhs.timestamp, rhs.analytics, rhs.resolution);
  }

  bool operator!=(const Telemetry &rhs) const { return !(rhs == *this); }
};

class TelemetryAnalyticsSerializer : public Serializer<TelemetryAnalytics> {
 public:
  TelemetryAnalytics from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const TelemetryAnalytics &object) const override;

 private:
  FireSmokeTelemetryItemSerializer fire_smoke_telemetry_item_serializer_;
  DetectorTelemetryItemSerializer detector_telemetry_item_serializer_;
  FallDetectionTelemetryItemSerializer fall_detection_telemetry_item_serializer_;
  BedExitTelemetryItemSerializer bed_exit_telemetry_item_serializer_;
  PPETelemetryItemSerializer ppe_telemetry_item_serializer_;
  WildfireTelemetryItemSerializer wildfire_telemetry_item_serializer_;
  FireSmokeTelemetryItemSerializer tunnel_firesmoke_telemetry_item_serializer_;
  FlareInspectionTelemetryItemSerializer flare_inspection_telemetry_item_serializer_;
  IntruderDetectionTelemetryItemSerializer intruder_detection_telemetry_item_serializer_;
};

class TelemetrySerializer : public Serializer<Telemetry> {
 public:
  Telemetry from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const Telemetry &object) const override;

 private:
  TelemetryAnalyticsSerializer analytics_serializer_;
  ResolutionSerializer resolution_serializer_;
  datetime::TimestampSerializer timestamp_serializer_;
};

}