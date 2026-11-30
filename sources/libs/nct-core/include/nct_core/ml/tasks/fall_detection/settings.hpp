#pragma once
#include "nct_core/geometry/primitives.hpp"
#include "nct_core/serialization.hpp"

namespace nct::ml {

struct FallDetectionSettings {
  float fall_threshold{0.5f};
  float detector_threshold{0.5f};
  std::optional<MultiPolygon> excluded_areas;
  std::optional<MultiPolygon> inclusion_areas;

  bool operator==(const FallDetectionSettings& rhs) const {
    return std::tie(fall_threshold, detector_threshold, excluded_areas, inclusion_areas) ==
           std::tie(rhs.fall_threshold, rhs.detector_threshold, rhs.excluded_areas, rhs.inclusion_areas);
  }

  bool operator!=(const FallDetectionSettings& rhs) const { return !(rhs == *this); }
};

class FallDetectionSettingsSerializer : public Serializer<FallDetectionSettings> {
 public:
  nlohmann::json to_json(const FallDetectionSettings& item) const override;
  FallDetectionSettings from_json(const nlohmann::json& json_object) const override;

 private:
  MultiPolygonSerializer multi_polygon_serializer_;
};

}