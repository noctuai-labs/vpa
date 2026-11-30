#pragma once

#include "nct_core/geometry/primitives.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"
#include "nct_core/ml/common/detection_status.hpp"

#include "nct_core/ml/tasks/fire_smoke/settings.hpp"
#include "magic_enum.hpp"

namespace nct::ml {

struct GridIdx {
  int32_t row;
  int32_t col;

  bool operator<(const GridIdx &rhs) const { return std::tie(row, col) < std::tie(rhs.row, rhs.col); }
  bool operator>(const GridIdx &rhs) const { return rhs < *this; }
  bool operator<=(const GridIdx &rhs) const { return !(rhs < *this); }
  bool operator>=(const GridIdx &rhs) const { return !(*this < rhs); }
};

struct WildfireCellResult {
  GridIdx cell_idx;
  float smoke_confidence;
  DetectionStatus smoke_status;
  RelativeBox box;

  friend std::ostream &operator<<(std::ostream &os, const WildfireCellResult &result) {
    os << "smoke_confidence: " << result.smoke_confidence
       << " smoke_status: " << magic_enum::enum_name(result.smoke_status) << " box: [" << result.box << "]";
    return os;
  }

  bool operator==(const WildfireCellResult &rhs) const {
    return std::tie(smoke_confidence, smoke_status, box) == std::tie(rhs.smoke_confidence, rhs.smoke_status, rhs.box);
  }
  bool operator!=(const WildfireCellResult &rhs) const { return !(rhs == *this); }
};

struct WildfireGridResult {
  float max_confidence{0.f};
  DetectionStatus smoke_status;
  std::optional<RelativeBox> suspected_box;
  std::vector<WildfireCellResult> cells;

  bool operator==(const WildfireGridResult &rhs) const {
    return std::tie(max_confidence, smoke_status, suspected_box, cells) ==
           std::tie(rhs.max_confidence, rhs.smoke_status, rhs.suspected_box, rhs.cells);
  }
  bool operator!=(const WildfireGridResult &rhs) const { return !(rhs == *this); }
};

class WildfireCellResultSerializer : public Serializer<WildfireCellResult> {
 public:
  WildfireCellResult from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const WildfireCellResult &object) const override;

 private:
  RelativeBoxSerializer relative_box_serializer_;
  DetectionStatusSerializer detection_status_serializer_;
};

class WildfireGridResultSerializer : public Serializer<WildfireGridResult> {
 public:
  WildfireGridResult from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const WildfireGridResult &object) const override;

 private:
  WildfireCellResultSerializer wildfire_cell_result_serializer_;
  RelativeBoxSerializer relative_box_serializer_;
  DetectionStatusSerializer detection_status_serializer_;
};

using WildfireTelemetryItem = TelemetryItem<WildfireGridResult, FireSmokeSettings>;
using WildfireTelemetryItemSerializer =
    TelemetryItemSerializer<WildfireTelemetryItem, WildfireGridResultSerializer, FireSmokeSettingsSerializer>;

}