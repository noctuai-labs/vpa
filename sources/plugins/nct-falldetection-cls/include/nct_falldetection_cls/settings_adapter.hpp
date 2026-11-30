#pragma once
#include <nct_plugin_common/analytic_settings.hpp>
#include "falldetection_workload.hpp"
#include <nct_settings/analytics/falldetection.hpp>

namespace nct::plugin {

using FallDetectionSettingsAdapter =
    SettingsAdapter<nct::ml::FallDetectionWorkload, nct::settings::FallDetectionModuleSerializer>;
}