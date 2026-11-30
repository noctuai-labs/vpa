#pragma once
#include <nct_plugin_common/analytic_settings.hpp>
#include "action_classification_workload.hpp"
#include <nct_settings/analytics/action_classification.hpp>

namespace nct::plugin {

using ActionClassificationSettingsAdapter = SettingsAdapter<ActionClassificationWorkload,
                                                            settings::JSONActionClassificationModuleSerializer>;
}