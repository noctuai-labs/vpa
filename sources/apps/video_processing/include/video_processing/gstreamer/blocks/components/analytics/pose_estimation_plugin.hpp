#pragma once

#include "../analytical_module.hpp"

namespace nct::gstreamer {

class PoseEstimationPlugin : public AAnalyticModule {
 public:
  PoseEstimationPlugin() : AAnalyticModule(factory_name) {}

  static constexpr std::string_view factory_name = "noctuai_pose_estimation";
};

}