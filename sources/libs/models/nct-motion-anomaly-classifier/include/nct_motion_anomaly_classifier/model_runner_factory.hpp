//
// Created by mkuprowski on 04.08.22.
//
#pragma once

#include "nct_core/ml/tasks/motion_anomaly.hpp"
#include "nct_settings/analytics/model.hpp"

namespace nct { namespace ml {

class MotionAnomalyModelRunnerFactory {
 public:
  [[nodiscard]] static std::unique_ptr<IMotionAnomalyModelRunner> get(float anomaly_threshold = 2.46f);
};

}  // noctuai
}  // ml
