#include "nct_administration/task_requirements.hpp"
#include "logging.hpp"
#include <magic_enum.hpp>

namespace nct {

std::unordered_map<AnalyticTask, Plugins> create_requirements_map() {
  return {{AnalyticTask::FireSmoke, Plugins{AnalyticPlugin::FireSmoke}},
          {AnalyticTask::FireSmokeTunnel, Plugins{AnalyticPlugin::FireSmokeTunnel}},
          {AnalyticTask::Wildfire, Plugins{AnalyticPlugin::Wildfire}},
          {AnalyticTask::FlareInspection, Plugins{AnalyticPlugin::FlareInspection}},
          {AnalyticTask::PPE, Plugins{AnalyticPlugin::Detector, AnalyticPlugin::Tracker, AnalyticPlugin::PPE}},
          {AnalyticTask::BedExit, Plugins{AnalyticPlugin::Detector, AnalyticPlugin::Tracker, AnalyticPlugin::BedExit}},
          {AnalyticTask::FallDetection,
           Plugins{AnalyticPlugin::Detector, AnalyticPlugin::Tracker, AnalyticPlugin::FallDetectionCls}},
          {AnalyticTask::IntruderDetection, Plugins{AnalyticPlugin::IntruderDetection}}};
}

Plugins TaskRequirements::get_required_plugins(const Analytics &tasks) {
  Log::debug(LOG_TAG, fmt::format("Getting requirements list for tasks: {}", tasks));

  static const auto requirements = create_requirements_map();

  Plugins required_plugins;

  for (const auto task : tasks) {
    if (!requirements.contains(task)) {
      Log::warn(LOG_TAG, fmt::format("Requirements for analytics: {} are not defined. Treating as empty.",
                                     magic_enum::enum_name(task)));
      continue;
    }

    const auto &task_requirements = requirements.at(task);
    required_plugins.insert(task_requirements.begin(), task_requirements.end());
  }

  Log::debug(LOG_TAG, fmt::format("Requirement list for tasks: {} is {}", tasks, required_plugins));

  return required_plugins;
}

}