#pragma once
#include "settings.hpp"
#include "nct_core/geometry/primitives.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"

#include <vector>

namespace nct::ml {

struct IntruderDetectionResult {
  float score{0.0};
  RelativeBox bbox{};

  IntruderDetectionResult(float confidence = 0.0, RelativeBox bounding_box = {})
      : score(confidence), bbox(bounding_box) {}

  bool operator==(const IntruderDetectionResult &rhs) const {
    return std::tie(score, bbox) == std::tie(rhs.score, rhs.bbox);
  }

  bool operator!=(const IntruderDetectionResult &rhs) const { return !(*this == rhs); }
};

struct IntruderDetectionTelemetry {
  std::vector<IntruderDetectionResult> intruder_detections{};
  std::vector<IntruderDetectionResult> other_detections{};

  bool operator==(const IntruderDetectionTelemetry &rhs) const {
    return intruder_detections == rhs.intruder_detections && other_detections == rhs.other_detections;
  }

  bool operator!=(const IntruderDetectionTelemetry &rhs) const { return !(*this == rhs); }
};

class IntruderDetectionResultSerializer : public Serializer<IntruderDetectionResult> {
 public:
  nlohmann::json to_json(const IntruderDetectionResult &item) const override;
  IntruderDetectionResult from_json(const nlohmann::json &json_object) const override;

 private:
  RelativeBoxSerializer relative_box_serializer_;
};

class IntruderDetectionTelemetryValueSerializer : public Serializer<IntruderDetectionTelemetry> {
 public:
  nlohmann::json to_json(const IntruderDetectionTelemetry &item) const override;
  IntruderDetectionTelemetry from_json(const nlohmann::json &json_object) const override;

 private:
  IntruderDetectionResultSerializer detection_result_serializer_;
};

using IntruderDetectionTelemetryItem = TelemetryItem<IntruderDetectionTelemetry, IntruderDetectionSettings>;
using IntruderDetectionTelemetryItemSerializer =
    TelemetryItemSerializer<IntruderDetectionTelemetryItem, IntruderDetectionTelemetryValueSerializer,
                            IntruderDetectionSettingsSerializer>;

}