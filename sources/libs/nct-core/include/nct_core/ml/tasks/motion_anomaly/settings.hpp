#pragma once
#include "nct_core/serialization.hpp"

namespace nct::ml {

struct MotionAnomalySettings {
  float threshold{2.46f};

  bool operator==(const MotionAnomalySettings &rhs) const { return threshold == rhs.threshold; }
  bool operator!=(const MotionAnomalySettings &rhs) const { return !(*this == rhs); }
};

class MotionAnomalySettingsSerializer : public Serializer<MotionAnomalySettings> {
 public:
  nlohmann::json to_json(const MotionAnomalySettings &item) const override;
  MotionAnomalySettings from_json(const nlohmann::json &json_object) const override;
};

}