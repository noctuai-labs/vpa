#pragma once
#include "settings.hpp"

#include "nct_core/ml/telemetry/telemetry_item.hpp"
#include "nct_core/ml/tasks/detector.hpp"

namespace nct::ml {

struct BedExitTelemetry {
  std::vector<DetectedObject> beds;
  std::vector<DetectedObject> people;
  std::vector<DetectedObject> heads;

  bool operator==(const BedExitTelemetry &rhs) const {
    return std::tie(beds, people, heads) == std::tie(rhs.beds, rhs.people, rhs.heads);
  }

  bool operator!=(const BedExitTelemetry &rhs) const { return !(rhs == *this); }
};

class BedExitTelemetryValueSerializer : public Serializer<BedExitTelemetry> {
 public:
  nlohmann::json to_json(const BedExitTelemetry &item) const override;
  BedExitTelemetry from_json(const nlohmann::json &json_object) const override;

 private:
  DetectedObjectSerializer detected_object_serializer_;
};

using BedExitTelemetryItem = TelemetryItem<BedExitTelemetry, BedExitSettings>;
using BedExitTelemetryItemSerializer =
    TelemetryItemSerializer<BedExitTelemetryItem, BedExitTelemetryValueSerializer, BedExitSettingsSerializer>;

}