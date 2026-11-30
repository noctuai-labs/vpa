//
// Created by mkuprowski on 02.08.22.
//
#pragma once
#include "nct_gstreamer/plugin/analytic.hpp"

namespace nct::gstreamer::plugin {

class MotionAnomalyPlugin : public AnalyticPlugin {
 public:
  MotionAnomalyPlugin();
  void initialize() override;
};

}
