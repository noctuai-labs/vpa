#pragma once

#include "nct_core/geometry/primitives.hpp"
#include <tuple>

namespace nct::ml {

struct FireSmokeSettings {
  float fire_threshold{0.5f};
  float smoke_threshold{0.5f};
  ConstRatioROIRect roi_rect = ConstRatioROIRect(RelativePoint(0.f, 0.f), RelativePoint(1.f, 1.f));

  bool operator==(const FireSmokeSettings &rhs) const {
    return std::tie(fire_threshold, smoke_threshold, roi_rect) ==
           std::tie(rhs.fire_threshold, rhs.smoke_threshold, rhs.roi_rect);
  }
  bool operator!=(const FireSmokeSettings &rhs) const { return !(rhs == *this); }
};

class FireSmokeSettingsSerializer : public Serializer<FireSmokeSettings> {
 public:
  nlohmann::json to_json(const FireSmokeSettings &item) const override;
  FireSmokeSettings from_json(const nlohmann::json &json_object) const override;

 private:
  ROIRectSerializer roi_rect_serializer_;
};

}