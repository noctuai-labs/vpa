#pragma once
#include "module.hpp"
#include <nct_core/ml/tasks/ppe.hpp>

namespace nct::settings {

using PPEModule = Module<ml::PPESettings>;
using PPEModuleSerializer = ModuleSerializer<ml::PPESettings, ml::PPESettingsSerializer>;

}