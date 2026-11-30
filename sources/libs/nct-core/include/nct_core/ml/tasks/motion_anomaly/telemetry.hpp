#pragma once
#include "settings.hpp"
#include "nct_core/ml/common/detected_object.hpp"
#include "nct_core/ml/common/detection_status.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"
#include "nct_core/serialization.hpp"

namespace nct::ml {

struct MotionAnomalyObject : public DetectedObject {
  DetectionStatus status;
  float score;
};

class MotionAnomalyObjectSerializer : public Serializer<MotionAnomalyObject> {
 public:
  MotionAnomalyObject from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const MotionAnomalyObject& object) const override;

 private:
  DetectedObjectSerializer detected_object_serializer_;
  DetectionStatusSerializer detection_status_serializer_;
};

using MotionAnomalyTelemetry = std::vector<MotionAnomalyObject>;
class MotionAnomalyTelemetrySerializer : public Serializer<MotionAnomalyTelemetry> {
 public:
  MotionAnomalyTelemetry from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const MotionAnomalyTelemetry& object) const override;

 private:
  MotionAnomalyObjectSerializer appearance_anomaly_object_serializer_;
};

using MotionAnomalyTelemetryItem = TelemetryItem<MotionAnomalyTelemetry, MotionAnomalySettings>;
using MotionAnomalyTelemetryItemSerializer =
    TelemetryItemSerializer<MotionAnomalyTelemetry, MotionAnomalyTelemetrySerializer, MotionAnomalySettingsSerializer>;
}