#pragma once
#include "module.hpp"
#include <nct_core/ml/tasks/bed_exit.hpp>

namespace nct::settings {

using BedExitModule = Module<ml::BedExitSettings>;
using BedExitModuleSerializer = ModuleSerializer<ml::BedExitSettings, ml::BedExitSettingsSerializer>;

}