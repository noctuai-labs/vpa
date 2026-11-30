#include "nct_core/ml/common/detection_status.hpp"

namespace nct::ml {

NLOHMANN_JSON_SERIALIZE_ENUM(DetectionStatus, {{DetectionStatus::NOT_SURE, "NOT_SURE"},
                                               {DetectionStatus::NOT_DETECTED, "NOT_DETECTED"},
                                               {DetectionStatus::DETECTED, "DETECTED"}});

DetectionStatus DetectionStatusSerializer::from_json(const nlohmann::json &json) const {
  return json.get<DetectionStatus>();
}

nlohmann::json DetectionStatusSerializer::to_json(const DetectionStatus &item) const { return item; }

}