#pragma once

#include "../analytical_module.hpp"
#include "nct_settings/analytics/detector.hpp"

namespace nct::gstreamer {

class DetectorPlugin : public AAnalyticModule {
 public:
  DetectorPlugin() : AAnalyticModule(factory_name) {}

  void set_analytic_settings(const settings::DetectorModule &settings) {
    auto serialized_content = settings_serializer_.to_json_string(settings);

    element_ptr->set_property(PROPERTY_NAME_ANALYTICS_SETTINGS, serialized_content);
  }

  static constexpr std::string_view factory_name = "noctuai_detector";

 private:
  settings::DetectorModuleSerializer settings_serializer_;
};

}