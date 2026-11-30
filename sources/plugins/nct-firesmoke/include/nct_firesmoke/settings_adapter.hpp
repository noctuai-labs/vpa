#pragma once
#include <nct_plugin_common/analytic_settings.hpp>
#include "nct_firesmoke/firesmoke_workload.hpp"
#include <nct_settings/analytics/firesmoke.hpp>

namespace nct::plugin {

using FiresmokeSettingsAdapter = SettingsAdapter<nct::ml::FiresmokeWorkload, nct::settings::FiresmokeModuleSerializer>;
}