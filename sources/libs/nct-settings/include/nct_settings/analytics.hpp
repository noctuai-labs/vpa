#pragma once

#include "nct_settings/analytics/bed_exit.hpp"
#include "nct_settings/analytics/detector.hpp"
#include "nct_settings/analytics/falldetection.hpp"
#include "nct_settings/analytics/firesmoke.hpp"
#include "nct_settings/analytics/flareinspection.hpp"
#include "nct_settings/analytics/intruderdetection.hpp"
#include "nct_settings/analytics/ppe.hpp"

#include <nct_core/task.hpp>
#include <nct_core/stream.hpp>

namespace nct::settings {

struct StreamAnalytics {
  std::optional<ml::FireSmokeSettings> fire_smoke = std::nullopt;
  std::optional<ml::FallDetectionSettings> fall_detection_cls = std::nullopt;
  std::optional<ml::DetectorSettings> detector = std::nullopt;
  std::optional<ml::BedExitSettings> bed_exit = std::nullopt;
  std::optional<ml::PPESettings> ppe = std::nullopt;
  std::optional<ml::FireSmokeSettings> wildfire = std::nullopt;
  std::optional<ml::FlareInspectionSettings> flareinspection = std::nullopt;
  std::optional<ml::FireSmokeSettings> tunnel_fire_smoke = std::nullopt;
  std::optional<ml::IntruderDetectionSettings> intruderdetection = std::nullopt;

  bool operator==(const StreamAnalytics &rhs) const {
    return std::tie(fire_smoke, tunnel_fire_smoke, wildfire, flareinspection, detector, fall_detection_cls, bed_exit,
                    ppe, intruderdetection) == std::tie(rhs.fire_smoke, rhs.tunnel_fire_smoke, rhs.wildfire,
                                                        rhs.flareinspection, rhs.detector, rhs.fall_detection_cls,
                                                        rhs.bed_exit, rhs.ppe, rhs.intruderdetection);
  }

  bool operator!=(const StreamAnalytics &rhs) const { return !(rhs == *this); }

  Analytics get_analytics() const {
    auto analytics = Analytics();
    if (fire_smoke) analytics.insert(AnalyticTask::FireSmoke);
    if (fall_detection_cls) analytics.insert(AnalyticTask::FallDetection);
    if (bed_exit) analytics.insert(AnalyticTask::BedExit);
    if (ppe) analytics.insert(AnalyticTask::PPE);
    if (wildfire) analytics.insert(AnalyticTask::Wildfire);
    if (flareinspection) analytics.insert(AnalyticTask::FlareInspection);
    if (tunnel_fire_smoke) analytics.insert(AnalyticTask::FireSmokeTunnel);
    if (intruderdetection) analytics.insert(AnalyticTask::IntruderDetection);

    return analytics;
  }
};

class StreamAnalyticsSerializer : public Serializer<StreamAnalytics> {
 public:
  nlohmann::json to_json(const StreamAnalytics &item) const override;
  StreamAnalytics from_json(const nlohmann::json &json_object) const override;

 private:
  ml::FireSmokeSettingsSerializer fire_smoke_settings_serializer_;
  ml::FlareInspectionSettingsSerializer flareinspection_settings_serializer_;
  ml::DetectorSettingsSerializer detector_settings_serializer_;
  ml::FallDetectionSettingsSerializer fall_detection_settings_serializer_;
  ml::BedExitSettingsSerializer bed_exit_settings_serializer_;
  ml::PPESettingsSerializer ppe_settings_serializer_;
  ml::IntruderDetectionSettingsSerializer intruder_detection_settings_serializer_;
};

struct AnalyticModules {
  FireSmokeModule fire_smoke;
  FireSmokeModule tunnel_fire_smoke;
  FireSmokeModule wildfire;
  FlareInspectionModule flare_inspection;
  DetectorModule detector;
  FallDetectionModule fall_detection_cls;
  BedExitModule bed_exit;
  PPEModule ppe;
  IntruderDetectionModule intruder_detection;

  bool operator==(const AnalyticModules &rhs) const {
    return std::tie(fire_smoke, tunnel_fire_smoke, wildfire, flare_inspection, detector, fall_detection_cls, bed_exit,
                    ppe, intruder_detection) == std::tie(rhs.fire_smoke, rhs.tunnel_fire_smoke, rhs.wildfire,
                                                         rhs.flare_inspection, rhs.detector, rhs.fall_detection_cls,
                                                         rhs.bed_exit, rhs.ppe, intruder_detection);
  }
  bool operator!=(const AnalyticModules &rhs) const { return !(rhs == *this); }
};

struct AnalyzedStream {
  StreamSettings stream;
  settings::StreamAnalytics analytics;

  bool operator==(const AnalyzedStream &rhs) const {
    return std::tie(stream, analytics) == std::tie(rhs.stream, rhs.analytics);
  }

  bool operator!=(const AnalyzedStream &rhs) const { return !(rhs == *this); }
};

class AnalyzedStreamSerializer : public Serializer<AnalyzedStream> {
 public:
  AnalyzedStream from_json(const nlohmann::json &json) const;
  nlohmann::json to_json(const AnalyzedStream &object) const;

 private:
  StreamSettingsSerializer stream_settings_serializer_;
  settings::StreamAnalyticsSerializer stream_analytics_serializer_;
};

using AnalyzedStreams = std::map<UUID, AnalyzedStream>;

class AnalyzedStreamsSerializer : public Serializer<AnalyzedStreams> {
 public:
  AnalyzedStreams from_json(const nlohmann::json &json) const;
  nlohmann::json to_json(const AnalyzedStreams &object) const;

 private:
  AnalyzedStreamSerializer analyzed_stream_serializer_;
};
}