#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class PoseEstimationPlugin : public AnalyticPlugin {
 public:
  PoseEstimationPlugin();
  void initialize() override;
};

}
