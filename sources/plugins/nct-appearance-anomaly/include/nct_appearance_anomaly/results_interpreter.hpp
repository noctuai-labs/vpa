#pragma once
#include "nct_core/ml/common/detection_status.hpp"

namespace nct {

struct AppearanceAnomalyResult {
  ml::DetectionStatus anomaly_detected;
  float probability;
};

class AppearanceAnomalyResultInterpreter {
 public:
  explicit AppearanceAnomalyResultInterpreter(float threshold);
  [[nodiscard]] nct::AppearanceAnomalyResult interpret(float score) const;

 private:
  float threshold_;
};

}