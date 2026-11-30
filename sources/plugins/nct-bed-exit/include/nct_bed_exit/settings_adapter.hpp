#pragma once
#include "nct_plugin_common/analytic_settings.hpp"
#include "bed_exit_workload.hpp"
#include "nct_settings/analytics/bed_exit.hpp"

namespace nct::plugin {

using BedExitSettingsAdapter = SettingsAdapter<nct::ml::BedExitWorkload, nct::settings::BedExitModuleSerializer>;
}