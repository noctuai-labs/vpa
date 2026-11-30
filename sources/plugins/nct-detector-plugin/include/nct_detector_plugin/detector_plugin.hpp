#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class DetectorPlugin : public AnalyticPlugin {
 public:
  DetectorPlugin();
  void initialize() override;
};

}
