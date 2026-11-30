#pragma once
#include "nct_core/serialization.hpp"

namespace nct::ml {

enum class DetectionStatus { DETECTED, NOT_DETECTED, NOT_SURE };

class DetectionStatusSerializer : public Serializer<DetectionStatus> {
 public:
  DetectionStatus from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const DetectionStatus& object) const override;
};

}