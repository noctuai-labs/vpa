#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class IntruderDetectionPlugin : public AnalyticPlugin {
 public:
  IntruderDetectionPlugin();
  void initialize() override;
};

}
