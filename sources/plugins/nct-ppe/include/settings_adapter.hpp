#pragma once
#include "ppe_workload.hpp"
#include <nct_plugin_common/analytic_settings.hpp>
#include <nct_settings/analytics/ppe.hpp>

namespace nct::plugin {

using PPESettingsAdapter = SettingsAdapter<nct::ml::PPEWorkload, nct::settings::PPEModuleSerializer>;
}