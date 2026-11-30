#pragma once
#include "nct_core/geometry/primitives.hpp"
#include "nct_core/serialization.hpp"

namespace nct::ml {

struct PPESettings {
  float person_detection_threshold{0.5f};
  float hat_threshold{0.5f};
  float vest_threshold{0.5f};
  std::optional<MultiPolygon> excluded_areas;
  std::optional<MultiPolygon> inclusion_areas;

  bool operator==(const PPESettings &rhs) const {
    return std::tie(person_detection_threshold, hat_threshold, vest_threshold, excluded_areas, inclusion_areas) ==
           std::tie(rhs.person_detection_threshold, rhs.hat_threshold, rhs.vest_threshold, rhs.excluded_areas,
                    rhs.inclusion_areas);
  }
  bool operator!=(const PPESettings &rhs) const { return !(rhs == *this); }
};

class PPESettingsSerializer : public Serializer<PPESettings> {
 public:
  nlohmann::json to_json(const PPESettings &item) const override;
  PPESettings from_json(const nlohmann::json &json_object) const override;

 private:
  MultiPolygonSerializer multi_polygon_serializer_;
};

}