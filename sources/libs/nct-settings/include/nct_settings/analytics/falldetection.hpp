#pragma once
#include "module.hpp"
#include <nct_core/ml/tasks/fall_detection.hpp>

namespace nct::settings {

using FallDetectionModule = Module<ml::FallDetectionSettings>;
using FallDetectionModuleSerializer = ModuleSerializer<ml::FallDetectionSettings, ml::FallDetectionSettingsSerializer>;
}