#pragma once
#include "nct_core/geometry/primitives.hpp"
#include "nct_core/serialization.hpp"

namespace nct::ml {

struct BedExitSettings {
  float bed_threshold{0.5f};
  float person_threshold{0.5f};
  float head_threshold{0.5f};
  std::optional<MultiPolygon> excluded_areas;
  std::optional<MultiPolygon> inclusion_areas;

  bool operator==(const BedExitSettings &rhs) const {
    return std::tie(bed_threshold, person_threshold, head_threshold) ==
           std::tie(rhs.bed_threshold, rhs.person_threshold, rhs.head_threshold);
  }

  bool operator!=(const BedExitSettings &rhs) const { return !(rhs == *this); }
};

class BedExitSettingsSerializer : public Serializer<BedExitSettings> {
 public:
  nlohmann::json to_json(const BedExitSettings &item) const override;
  BedExitSettings from_json(const nlohmann::json &json_object) const override;

 private:
  MultiPolygonSerializer multi_polygon_serializer_;
};

}