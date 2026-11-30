#include "nct_firesmoke/firesmoke_plugin.hpp"
#include "nct_firesmoke/settings_adapter.hpp"
#include "nct_firesmoke/firesmoke_workload.hpp"

#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

#include <nct_core/utils/env.hpp>

namespace nct::gstreamer::plugin {

FiresmokePlugin::FiresmokePlugin() : AnalyticPlugin(nct::AnalyticPlugin::FireSmoke) {}

void FiresmokePlugin::initialize() {
  auto smoothing_time_ms = EnvProvider::get("VPA_FIRESMOKE_SMOOTHING_TIME_MS", 2000);
  static auto static_settings = ml::StaticWildfireSettings{
      true, ml::MaxChangeRateFilterSettings{datetime::Milliseconds(smoothing_time_ms)},
      ml::MaxChangeRateFilterSettings{datetime::Milliseconds(smoothing_time_ms)}, 56, ml::firesmoke::Variant::Standard};

  auto firesmoke_workload = std::make_shared<ml::FiresmokeWorkload>(name_, cuda_parameters, static_settings);
  workload = firesmoke_workload;

  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());

  settings_adapter = std::make_unique<nct::plugin::FiresmokeSettingsAdapter>(firesmoke_workload);
}

}