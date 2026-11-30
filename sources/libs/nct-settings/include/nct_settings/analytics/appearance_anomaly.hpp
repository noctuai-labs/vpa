#pragma once
#include "module.hpp"
#include <nct_core/ml/tasks/appearance_anomaly.hpp>

namespace nct::settings {

using AppearanceAnomalyModule = Module<ml::AppearanceAnomalySettings>;
using AppearanceAnomalyModuleSerializer =
    ModuleSerializer<ml::AppearanceAnomalySettings, ml::AppearanceAnomalySettingsSerializer>;

}