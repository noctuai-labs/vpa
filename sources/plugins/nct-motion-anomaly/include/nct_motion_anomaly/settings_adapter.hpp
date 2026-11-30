//
// Created by mkuprowski on 19.09.22.
//

#pragma once

#include "motion_anomaly_workload.hpp"
#include "../../../nct-plugin-common/include/nct_plugin_common/analytic_settings.hpp"  //Tak wiem, ta ścieżka jest straszna, ale póki co nie umiem wytłumaczyć dlaczego <nct-plugin-common/analytic_settings.hpp> nie działa
#include <nct_settings/analytics/motion_anomaly.hpp>

namespace nct::plugin {

using MotionAnomalySettingsAdapter =
    SettingsAdapter<nct::MotionAnomalyWorkload, nct::settings::MotionAnomalyModuleSerializer>;
}