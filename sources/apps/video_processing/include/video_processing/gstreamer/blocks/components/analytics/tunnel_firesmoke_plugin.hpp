#pragma once

#include "../analytical_module.hpp"
#include "nct_settings/analytics/firesmoke.hpp"

namespace nct::gstreamer {

class TunnelFiresmokePlugin : public AAnalyticModule {
 public:
  TunnelFiresmokePlugin() : AAnalyticModule(factory_name) {}

  void set_analytic_settings(const settings::FireSmokeModule &settings) {
    auto serialized_content = settings_serializer_.to_json_string(settings);

    element_ptr->set_property(PROPERTY_NAME_ANALYTICS_SETTINGS, serialized_content);
  }

  static constexpr std::string_view factory_name = "noctuai_tunnel_firesmoke";

 private:
  settings::FiresmokeModuleSerializer settings_serializer_;
};

}