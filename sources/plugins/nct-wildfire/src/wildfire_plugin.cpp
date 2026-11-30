#include "nct_wildfire/wildfire_plugin.hpp"
#include "nct_wildfire/settings_adapter.hpp"
#include "nct_wildfire/wildfire_workload.hpp"

#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

#include <nct_core/utils/env.hpp>

namespace nct::gstreamer::plugin {

WildfirePlugin::WildfirePlugin() : AnalyticPlugin(nct::AnalyticPlugin::Wildfire) {}

void WildfirePlugin::initialize() {
  auto smoothing_time_ms = EnvProvider::get("VPA_WILDFIRE_SMOOTHING_TIME_MS", 2000);
  auto grid_resolution_str = EnvProvider::get("VPA_WILDFIRE_GRID", "4x4");
  auto first_step_threshold = EnvProvider::get("VPA_WILDFIRE_FIRST_STEP_THRESHOLD", 0.3f);

  static auto static_settings =
      ml::StaticWildfireSettings{ml::MaxChangeRateFilterSettings{datetime::Milliseconds(smoothing_time_ms)},
                                 Resolution(grid_resolution_str), first_step_threshold};

  auto wildfire_workload = std::make_shared<ml::WildfireWorkload>(name_, cuda_parameters, static_settings);

  workload = wildfire_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::WildfireSettingsAdapter>(wildfire_workload);
}

}