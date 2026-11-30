#pragma once
#include "module.hpp"
#include <nct_core/ml/tasks/pose_estimation.hpp>

namespace nct::settings {

using PoseEstimationModule = Module<ml::pose::PoseEstimationSettings>;
using PoseEstimationModuleSerializer =
    ModuleSerializer<ml::pose::PoseEstimationSettings, ml::pose::PoseEstimationSettingsSerializer>;
}