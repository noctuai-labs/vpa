#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class WildfirePlugin : public AnalyticPlugin {
 public:
  WildfirePlugin();
  void initialize() override;
};

}
