#pragma once

#include "nct_core/ml/telemetry.hpp"
#include <nct_core/ml/tasks/flareinspection.hpp>
#include <nct_core/time.hpp>
#include <nct_settings/analytics/detector.hpp>

#include <optional>

namespace nct::ml::meta {

struct FrameMeta {
  UUID stream_id;
  TelemetryAnalytics telemetry;  // TODO: Rename me as "analytics_result" or something.
  datetime::Timestamp timestamp;
  Resolution original_resolution = Resolution(1920, 1080);
  Resolution processing_resolution = Resolution(1920, 1080);
  std::optional<int> frame_number;

  void merge(const FrameMeta &rhs) { telemetry.merge(rhs.telemetry); }

  bool operator==(const FrameMeta &rhs) const {
    // comparison of "timestamp" member is omitted on purpose
    return telemetry == rhs.telemetry && original_resolution == rhs.original_resolution &&
           processing_resolution == rhs.processing_resolution && frame_number == rhs.frame_number;
  }

  bool operator!=(const FrameMeta &rhs) const { return !(rhs == *this); }
};

}