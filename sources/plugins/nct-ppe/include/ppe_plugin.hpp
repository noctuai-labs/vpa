#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class PPEPlugin : public AnalyticPlugin {
 public:
  PPEPlugin();
  void initialize() override;
};

}
