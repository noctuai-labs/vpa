#pragma once

#include "../analytical_module.hpp"

namespace nct::gstreamer {

class MotionAnomalyPlugin : public AAnalyticModule {
 public:
  MotionAnomalyPlugin() : AAnalyticModule(factory_name) {}

  static constexpr std::string_view factory_name = "noctuai_motion_anomaly";
};

}