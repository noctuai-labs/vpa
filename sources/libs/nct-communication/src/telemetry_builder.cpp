#include "nct_communication/telemetry_builder.hpp"
#include "nct_core/task.hpp"

namespace nct::communication {

using namespace nct::ml;

TelemetryAnalytics TelemetryBuilder::build(const ml::meta::FrameMeta &frame_meta) {
  return frame_meta.telemetry;
  //  TelemetryAnalytics analytics;
  //  const auto &properties = frame_meta.properties;
  //
  //  analytics.detector = DetectorTelemetryItem{create_detector_telemetry(frame_meta), properties.detector_settings};
  //
  //  if (properties.fire_smoke) {
  //    analytics.fire_smoke = *properties.fire_smoke;
  //  }
  //
  //  if (properties.flare_inspection) {
  //    analytics.flareinspection = properties.flare_inspection;
  //  }
  //
  //  if (properties.wildfire) {
  //    analytics.wildfire = properties.wildfire;
  //  }
  //
  //  if (properties.tunnel_fire_smoke) {
  //    analytics.tunnel_firesmoke = properties.tunnel_fire_smoke;
  //  }
  //
  //  if (properties.bed_exit) {
  //    analytics.bed_exit = properties.bed_exit;
  //  }
  //
  //  if (properties.ppe) {
  //    analytics.ppe = properties.ppe;
  //  }
  //
  //  if (properties.fall_detection) {
  //    analytics.fall_detection = properties.fall_detection;
  //  }
  //
  //  return analytics;
}
}
