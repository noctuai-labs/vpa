#pragma once
#include <nct_core/batch.hpp>
#include "nct_core/ml/common/detection_status.hpp"
#include <nct_core/ml/tasks/ppe.hpp>
#include <nct_settings/analytics/ppe.hpp>

namespace nct::ml {

struct PPEResult {
  DetectionStatus helmet_present;
  float helmet_present_probability;

  DetectionStatus vest_present;
  float vest_present_probability;
};

class PPEResultInterpreter {
 public:
  [[nodiscard]] PPEResult interpret(const PPEScore& score, const PPESettings& settings) const;
};

}