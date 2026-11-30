#pragma once
#include "settings.hpp"

#include "nct_core/ml/common/detected_object.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"

namespace nct::ml {

class DetectorTelemetry {
 public:
  std::vector<DetectedObject> objects;

  bool operator==(const DetectorTelemetry &rhs) const { return objects == rhs.objects; }
  bool operator!=(const DetectorTelemetry &rhs) const { return !(rhs == *this); }
};

class DetectorTelemetryValueSerializer : public Serializer<DetectorTelemetry> {
 public:
  nlohmann::json to_json(const DetectorTelemetry &item) const override;
  DetectorTelemetry from_json(const nlohmann::json &json_object) const override;

 private:
  DetectedObjectSerializer detected_object_serializer_;
};

using DetectorTelemetryItem = TelemetryItem<DetectorTelemetry, DetectorSettings>;
using DetectorTelemetryItemSerializer =
    TelemetryItemSerializer<DetectorTelemetryItem, DetectorTelemetryValueSerializer, DetectorSettingsSerializer>;
}