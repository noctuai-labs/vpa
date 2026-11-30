#pragma once
#include "module.hpp"
#include <nct_core/ml/tasks/firesmoke.hpp>

namespace nct::settings {

using FireSmokeModule = Module<ml::FireSmokeSettings>;
using FiresmokeModuleSerializer = ModuleSerializer<ml::FireSmokeSettings, ml::FireSmokeSettingsSerializer>;

}