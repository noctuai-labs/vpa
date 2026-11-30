#pragma once

#include "settings.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"
#include "nct_core/ml/common/detected_object.hpp"
#include "nct_core/ml/common/detection_status.hpp"

namespace nct::ml {

struct AppearanceAnomalyObject : public DetectedObject {
  DetectionStatus status;
  float score;
};

class AppearanceAnomalyObjectSerializer : public Serializer<AppearanceAnomalyObject> {
 public:
  AppearanceAnomalyObject from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const AppearanceAnomalyObject& object) const override;

 private:
  DetectedObjectSerializer detected_object_serializer_;
  DetectionStatusSerializer detection_status_serializer_;
};

using AppearanceAnomalyTelemetry = std::vector<AppearanceAnomalyObject>;

class AppearanceAnomalyTelemetrySerializer : public Serializer<AppearanceAnomalyTelemetry> {
 public:
  AppearanceAnomalyTelemetry from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const AppearanceAnomalyTelemetry& object) const override;

 private:
  AppearanceAnomalyObjectSerializer appearance_anomaly_object_serializer_;
};

using AppearanceAnomalyTelemetryItem = TelemetryItem<AppearanceAnomalyTelemetry, AppearanceAnomalySettings>;
using AppearanceAnomalyTelemetryItemSerializer =
    TelemetryItemSerializer<AppearanceAnomalyTelemetry, AppearanceAnomalyTelemetrySerializer,
                            AppearanceAnomalySettingsSerializer>;
}