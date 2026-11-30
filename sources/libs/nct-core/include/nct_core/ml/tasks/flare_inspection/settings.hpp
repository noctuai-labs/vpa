#pragma once
#include "nct_core/geometry/primitives.hpp"
#include <unordered_map>

namespace nct::ml {

namespace {
const float default_threshold{0.3};
}

struct FlareInspectionSettings {
  using MonitoringZonesType = std::unordered_map<std::string, RelativeBox>;
  float fire_threshold;
  float smoke_threshold;
  MonitoringZonesType monitoring_zones;

  static const std::string default_frame_id;

  FlareInspectionSettings(const float fire_th = default_threshold, const float smoke_th = default_threshold,
                          const MonitoringZonesType &zones = {{default_frame_id, RelativeBox{RelativePoint(0, 0),
                                                                                             RelativePoint(1.0, 1.0)}}})
      : fire_threshold(fire_th), smoke_threshold(smoke_th), monitoring_zones(zones) {}

  bool operator==(const FlareInspectionSettings &rhs) const {
    return std::tie(fire_threshold, smoke_threshold, monitoring_zones) ==
           std::tie(rhs.fire_threshold, rhs.smoke_threshold, rhs.monitoring_zones);
  }

  bool operator!=(const FlareInspectionSettings &rhs) const { return !(rhs == *this); }
};

class FlareInspectionSettingsSerializer : public Serializer<FlareInspectionSettings> {
 public:
  nlohmann::json to_json(const FlareInspectionSettings &item) const override;
  FlareInspectionSettings from_json(const nlohmann::json &json_object) const override;

 private:
  RelativeBoxSerializer box_serializer_;
};

}