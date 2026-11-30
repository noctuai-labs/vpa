#pragma once
#include <nct_core/task.hpp>

namespace nct {

class TaskRequirements {
 public:
  [[nodiscard]] static Plugins get_required_plugins(const Analytics &tasks);
};

}