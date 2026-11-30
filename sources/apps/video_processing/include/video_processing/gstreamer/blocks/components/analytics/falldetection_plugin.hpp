#pragma once

#include "../analytical_module.hpp"
#include "nct_settings/analytics/falldetection.hpp"

namespace nct::gstreamer {

class FallDetectionPlugin : public AAnalyticModule {
 public:
  FallDetectionPlugin() : AAnalyticModule(factory_name) {}

  void set_analytic_settings(const settings::FallDetectionModule &settings) {
    auto serialized_content = settings_serializer_.to_json_string(settings);

    element_ptr->set_property(PROPERTY_NAME_ANALYTICS_SETTINGS, serialized_content);
  }

  static constexpr std::string_view factory_name = "noctuai_falldetection_cls";

 private:
  settings::FallDetectionModuleSerializer settings_serializer_;
};

}