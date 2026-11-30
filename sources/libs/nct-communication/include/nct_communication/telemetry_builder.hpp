#pragma once
#include "telemetry.hpp"
#include <nct_core/meta/frame_meta.hpp>

namespace nct::communication {

class TelemetryBuilder {
 public:
  static ml::TelemetryAnalytics build(const ml::meta::FrameMeta &frame_meta);
};

}