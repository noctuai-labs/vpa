#pragma once
#include "module.hpp"
#include <nct_core/ml/tasks/action_recognition.hpp>

namespace nct::settings {

using ActionClassificationModule = Module<ml::har::ActionSettings>;
using ActionClassificationModuleSerializer =
    ModuleSerializer<ml::har::ActionSettings, ml::har::ActionClassificationSettingsSerializer>;

}