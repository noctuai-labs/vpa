#pragma once

#include "../analytical_module.hpp"
#include "nct_settings/analytics/flareinspection.hpp"

namespace nct::gstreamer {

class FlareInspectionPlugin : public AAnalyticModule {
 public:
  FlareInspectionPlugin() : AAnalyticModule(factory_name) {}

  void set_analytic_settings(const settings::FlareInspectionModule &settings) {
    auto serialized_content = settings_serializer_.to_json_string(settings);

    element_ptr->set_property(PROPERTY_NAME_ANALYTICS_SETTINGS, serialized_content);
  }

  static constexpr std::string_view factory_name = "noctuai_flareinspection";

 private:
  settings::FlareInspectionModuleSerializer settings_serializer_;
};

}