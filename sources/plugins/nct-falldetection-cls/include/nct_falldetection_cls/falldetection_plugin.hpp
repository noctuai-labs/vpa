#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class FallDetectionPlugin : public AnalyticPlugin {
 public:
  FallDetectionPlugin();
  void initialize() override;
};

}
