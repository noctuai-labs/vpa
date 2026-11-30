#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class FiresmokePlugin : public AnalyticPlugin {
 public:
  FiresmokePlugin();
  void initialize() override;
};

}
