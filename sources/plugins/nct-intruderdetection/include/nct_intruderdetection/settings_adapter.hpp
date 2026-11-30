#pragma once

#include "intruderdetection_workload.hpp"
#include <nct_plugin_common/analytic_settings.hpp>

namespace nct::plugin {

using IntruderdetectionSettingsAdapter =
    SettingsAdapter<nct::ml::IntruderdetectionWorkload, nct::settings::IntruderDetectionModuleSerializer>;
}