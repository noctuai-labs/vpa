#pragma once

#include "../analytical_module.hpp"
#include <nct_settings/analytics/ppe.hpp>

namespace nct::gstreamer {

class PPEPlugin : public AAnalyticModule {
 public:
  PPEPlugin() : AAnalyticModule(factory_name){};

  void set_analytic_settings(const settings::PPEModule &settings) {
    auto serialized_content = settings_serializer_.to_json_string(settings);

    element_ptr->set_property(PROPERTY_NAME_ANALYTICS_SETTINGS, serialized_content);
  }

  static constexpr std::string_view factory_name = "noctuai_ppe";

 private:
  settings::PPEModuleSerializer settings_serializer_;
};

}