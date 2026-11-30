#pragma once
#include "module.hpp"
#include "nct_core/ml/tasks/motion_anomaly.hpp"

namespace nct::settings {

using MotionAnomalyModule = Module<ml::MotionAnomalySettings>;
using JSONMotionAnomalyModuleSerializer = ModuleSerializer<ml::MotionAnomalySettings, ml::MotionAnomalySerializer>;

}