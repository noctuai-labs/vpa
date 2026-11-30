#pragma once

#include "../analytical_module.hpp"

namespace nct::gstreamer {

class ActionClassificationPlugin : public AAnalyticModule {
 public:
  ActionClassificationPlugin() : AAnalyticModule(factory_name) {}

  static constexpr std::string_view factory_name = "noctuai_action_classification";
};

}