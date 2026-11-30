#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class ActionClassificationPlugin : public AnalyticPlugin {
 public:
  ActionClassificationPlugin();
  void initialize() override;
};

}
