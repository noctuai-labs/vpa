#pragma once
#include "nct_core/serialization.hpp"

namespace nct::ml {

struct PoseEstimationSettings {
  float threshold{0.5f};

  bool operator==(const PoseEstimationSettings &rhs) const { return std::tie(threshold) == std::tie(rhs.threshold); }
  bool operator!=(const PoseEstimationSettings &rhs) const { return !(*this == rhs); }
};

class PoseEstimationSettingsSerializer : public Serializer<PoseEstimationSettings> {
 public:
  nlohmann::json to_json(const PoseEstimationSettings &item) const override;
  PoseEstimationSettings from_json(const nlohmann::json &json_object) const override;
};

}