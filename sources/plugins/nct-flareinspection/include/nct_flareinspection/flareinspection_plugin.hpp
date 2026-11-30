#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class FlareinspectionPlugin : public AnalyticPlugin {
 public:
  FlareinspectionPlugin();
  void initialize() override;
};

}
