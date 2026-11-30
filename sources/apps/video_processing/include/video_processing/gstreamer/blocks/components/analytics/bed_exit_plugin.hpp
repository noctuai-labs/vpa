#pragma once

#include "../analytical_module.hpp"
#include <nct_settings/analytics/bed_exit.hpp>

namespace nct::gstreamer {

class BedExitPlugin : public AAnalyticModule {
 public:
  BedExitPlugin() : AAnalyticModule(factory_name) {}

  void set_analytic_settings(const settings::BedExitModule &settings) {
    auto serialized_content = settings_serializer_.to_json_string(settings);

    element_ptr->set_property(PROPERTY_NAME_ANALYTICS_SETTINGS, serialized_content);
  }

  static constexpr std::string_view factory_name = "noctuai_bed_exit";

 private:
  settings::BedExitModuleSerializer settings_serializer_;
};

}