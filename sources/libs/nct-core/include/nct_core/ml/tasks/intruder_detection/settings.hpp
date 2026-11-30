#pragma once
#include "nct_core/geometry/primitives.hpp"

namespace nct::ml {

struct IntruderDetectionSettings {
  float detection_threshold{0.5f};
  MultiPolygon inclusion_areas;

  bool operator==(const IntruderDetectionSettings &rhs) const {
    return std::tie(detection_threshold, inclusion_areas) == std::tie(rhs.detection_threshold, rhs.inclusion_areas);
  }

  bool operator!=(const IntruderDetectionSettings &rhs) const { return !(rhs == *this); }
};

class IntruderDetectionSettingsSerializer : public Serializer<IntruderDetectionSettings> {
 public:
  nlohmann::json to_json(const IntruderDetectionSettings &item) const override;
  IntruderDetectionSettings from_json(const nlohmann::json &json_object) const override;

 private:
  MultiPolygonSerializerV2 multi_polygon_serializer_;
};

}