#pragma once
#include "settings.hpp"

#include "nct_core/geometry/primitives.hpp"
#include "nct_core/ml/common/detection_status.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"

#include <optional>
#include <magic_enum.hpp>

namespace nct::ml {

struct FireSmokeTelemetry {
  DetectionStatus fire_status;
  float fire_score;
  DetectionStatus smoke_status;
  float smoke_score;
  std::optional<RelativeBox> suspected_box;

  bool operator==(const FireSmokeTelemetry &rhs) const {
    return fire_status == rhs.fire_status && fire_score == rhs.fire_score && smoke_status == rhs.smoke_status &&
           smoke_score == rhs.smoke_score && suspected_box == rhs.suspected_box;
  }

  bool operator!=(const FireSmokeTelemetry &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const FireSmokeTelemetry &result) {
    os << "fire_status: " << magic_enum::enum_name(result.fire_status) << " fire_score: " << result.fire_score
       << " smoke_status: " << magic_enum::enum_name(result.smoke_status) << " smoke_score: " << result.smoke_score
       << " suspected_box: {";
    if (result.suspected_box)
      os << *(result.suspected_box);
    else
      os << "none";
    os << "}";

    return os;
  }
};

class FireSmokeTelemetryValueSerializer : public Serializer<FireSmokeTelemetry> {
 public:
  FireSmokeTelemetry from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const FireSmokeTelemetry &object) const override;

 private:
  DetectionStatusSerializer detection_status_serializer_;
  RelativeBoxSerializer relative_box_serializer_;
};

using FireSmokeTelemetryItem = TelemetryItem<FireSmokeTelemetry, FireSmokeSettings>;
using FireSmokeTelemetryItemSerializer =
    TelemetryItemSerializer<FireSmokeTelemetryItem, FireSmokeTelemetryValueSerializer, FireSmokeSettingsSerializer>;
}