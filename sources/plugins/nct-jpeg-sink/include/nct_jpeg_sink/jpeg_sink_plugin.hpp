#pragma once

#include <nct_gstreamer/plugin/analytic.hpp>

namespace nct::gstreamer::plugin {

class JpegSinkPlugin : public AnalyticPlugin {
 public:
  JpegSinkPlugin();
  void initialize() override;
};

}
