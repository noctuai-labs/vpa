#pragma once

#include "flareinspection_workload.hpp"
#include <nct_plugin_common/analytic_settings.hpp>
#include <nct_settings/analytics/flareinspection.hpp>

namespace nct::plugin {

using FlareinspectionSettingsAdapter =
    SettingsAdapter<nct::ml::FlareinspectionWorkload, nct::settings::FlareInspectionModuleSerializer>;
}