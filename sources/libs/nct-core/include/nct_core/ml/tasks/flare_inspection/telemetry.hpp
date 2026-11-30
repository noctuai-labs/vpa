#pragma once
#include "settings.hpp"

#include "nct_core/ml/telemetry/telemetry_item.hpp"
#include "nct_core/ml/common/detection_status.hpp"
#include "nct_core/geometry/primitives.hpp"

#include <optional>

namespace nct::ml {

struct FlareDetectionResult {
  DetectionStatus status{ml::DetectionStatus::NOT_DETECTED};
  float score{0.0};
  std::optional<RelativeBox> suspected_box{std::nullopt};

  bool operator==(const FlareDetectionResult &rhs) const {
    return std::tie(status, score, suspected_box) == std::tie(rhs.status, rhs.score, rhs.suspected_box);
  }
  bool operator!=(const FlareDetectionResult &rhs) const { return !(*this == rhs); }
};

struct FlareInspectionSingleRoiResult {
  std::string roi_id;
  FlareDetectionResult fire_result;
  FlareDetectionResult smoke_result;

  explicit FlareInspectionSingleRoiResult(const std::string &id = "", const FlareDetectionResult &fire = {},
                                          const FlareDetectionResult &smoke = {})
      : roi_id(id), fire_result(fire), smoke_result(smoke) {}

  bool operator==(const FlareInspectionSingleRoiResult &rhs) const {
    return roi_id == rhs.roi_id && fire_result == rhs.fire_result && smoke_result == rhs.smoke_result;
  }

  bool operator!=(const FlareInspectionSingleRoiResult &rhs) const { return !(*this == rhs); }
};

using FlareInspectionTelemetry = std::vector<FlareInspectionSingleRoiResult>;

class FlareInspectionTelemetryValueSerializer : public Serializer<FlareInspectionTelemetry> {
 public:
  nlohmann::json to_json(const FlareInspectionTelemetry &item) const override;
  FlareInspectionTelemetry from_json(const nlohmann::json &json_object) const override;

 private:
  nlohmann::json create_single_roi_telemetry(const FlareInspectionTelemetry::value_type &item) const;
  nlohmann::json create_fire_smoke_telemetry(const FlareInspectionTelemetry::value_type &item,
                                             std::string_view fire_or_smoke) const;
  RelativeBoxSerializer bbox_serializer_;
  DetectionStatusSerializer detection_status_serializer_;
};

using FlareInspectionTelemetryItem = TelemetryItem<FlareInspectionTelemetry, FlareInspectionSettings>;
using FlareInspectionTelemetryItemSerializer =
    TelemetryItemSerializer<FlareInspectionTelemetryItem, FlareInspectionTelemetryValueSerializer,
                            FlareInspectionSettingsSerializer>;

}