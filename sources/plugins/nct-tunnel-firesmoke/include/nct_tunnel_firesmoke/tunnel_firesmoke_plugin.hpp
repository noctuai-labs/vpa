#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class TunnelFiresmokePlugin : public AnalyticPlugin {
 public:
  TunnelFiresmokePlugin();
  void initialize() override;
};

}
