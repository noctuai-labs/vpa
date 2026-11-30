#pragma once
#include "pose_estimation_workload.hpp"
#include <nct_plugin_common/analytic_settings.hpp>
#include <nct_settings/analytics/pose_estimation.hpp>

namespace nct::plugin {

using PoseEstimationSettingsAdapter =
    SettingsAdapter<nct::PoseEstimationWorkload, nct::settings::PoseEstimationModuleSerializer>;
}