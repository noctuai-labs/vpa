#pragma once

#include "../analytical_module.hpp"
#include <nct_settings/analytics/intruderdetection.hpp>

namespace nct::gstreamer {

class IntruderDetectionPlugin : public AAnalyticModule {
 public:
  IntruderDetectionPlugin() : AAnalyticModule(factory_name) {}

  void set_analytic_settings(const settings::IntruderDetectionModule &settings) {
    auto serialized_content = settings_serializer_.to_json_string(settings);

    element_ptr->set_property(PROPERTY_NAME_ANALYTICS_SETTINGS, serialized_content);
  }

  static constexpr std::string_view factory_name = "noctuai_intruderdetection";

 private:
  settings::IntruderDetectionModuleSerializer settings_serializer_;
};

}