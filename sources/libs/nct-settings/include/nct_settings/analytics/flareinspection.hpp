#pragma once

#include "module.hpp"
#include <nct_core/ml/tasks/flareinspection.hpp>

namespace nct::settings {

using FlareInspectionModule = Module<ml::FlareInspectionSettings>;
using FlareInspectionModuleSerializer =
    ModuleSerializer<ml::FlareInspectionSettings, ml::FlareInspectionSettingsSerializer>;

}