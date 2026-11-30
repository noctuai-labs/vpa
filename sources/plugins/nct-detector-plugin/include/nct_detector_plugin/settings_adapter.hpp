#pragma once
#include "detector_workload.hpp"
#include <nct_plugin_common/analytic_settings.hpp>
#include <nct_settings/analytics/detector.hpp>

namespace nct::plugin {

using DetectorSettingsAdapter = SettingsAdapter<nct::ml::DetectorWorkload, nct::settings::DetectorModuleSerializer>;
}