#pragma once

#include "nct_gstreamer/plugin/analytic.hpp"

namespace nct::gstreamer::plugin {

class BedExitPlugin : public AnalyticPlugin {
 public:
  BedExitPlugin();
  void initialize() override;
};

}
