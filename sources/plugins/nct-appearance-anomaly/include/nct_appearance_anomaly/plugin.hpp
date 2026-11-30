#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class AppearanceAnomalyPlugin : public AnalyticPlugin {
 public:
  AppearanceAnomalyPlugin();
  void initialize() override;
};

}
