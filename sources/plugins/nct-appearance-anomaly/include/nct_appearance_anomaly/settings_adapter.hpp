#pragma once
#include <nct_plugin_common/analytic_settings.hpp>
#include "workload.hpp"
#include <nct_settings/analytics/appearance_anomaly.hpp>

namespace nct::plugin {

using AppearanceAnomalySettingsAdapter = SettingsAdapter<nct::AppearanceAnomalyWorkload,
                                                         nct::settings::JSONAppearanceAnomalyModuleSerializer>;
}