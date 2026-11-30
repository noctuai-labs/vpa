#pragma once
#include <nct_plugin_common/analytic_settings.hpp>
#include "nct_tunnel_firesmoke/tunnel_firesmoke_workload.hpp"
#include <nct_settings/analytics/firesmoke.hpp>

namespace nct::plugin {

using TunnelFiresmokeSettingsAdapter =
    SettingsAdapter<nct::ml::TunnelFiresmokeWorkload, nct::settings::FiresmokeModuleSerializer>;
}