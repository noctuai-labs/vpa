#pragma once

#include "../analytical_module.hpp"

namespace nct::gstreamer {

class AppearanceAnomalyPlugin : public AAnalyticModule {
 public:
  AppearanceAnomalyPlugin() : AAnalyticModule(factory_name) {}

  static constexpr std::string_view factory_name = "noctuai_appearance_anomaly";
};

}