#pragma once
#include "module.hpp"
#include <nct_core/ml/tasks/detector.hpp>

namespace nct::settings {

using DetectorModule = Module<ml::DetectorSettings>;
using DetectorModuleSerializer = ModuleSerializer<ml::DetectorSettings, ml::DetectorSettingsSerializer>;
}