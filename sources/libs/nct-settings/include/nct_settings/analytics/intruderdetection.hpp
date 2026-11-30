#pragma once

#include "module.hpp"
#include <nct_core/ml/tasks/intruderdetection.hpp>

namespace nct::settings {

using IntruderDetectionModule = Module<ml::IntruderDetectionSettings>;
using IntruderDetectionModuleSerializer =
    ModuleSerializer<ml::IntruderDetectionSettings, ml::IntruderDetectionSettingsSerializer>;

}