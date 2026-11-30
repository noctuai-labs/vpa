#include "nct_tunnel_firesmoke/tunnel_firesmoke_plugin.hpp"
#include "nct_tunnel_firesmoke/settings_adapter.hpp"
#include "nct_tunnel_firesmoke/tunnel_firesmoke_workload.hpp"

#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

#include <nct_core/utils/env.hpp>

namespace nct::gstreamer::plugin {

TunnelFiresmokePlugin::TunnelFiresmokePlugin() : AnalyticPlugin(nct::AnalyticPlugin::FireSmokeTunnel) {}

void TunnelFiresmokePlugin::initialize() {
  auto smoothing_time_ms = EnvProvider::get("VPA_FIRESMOKE_TUNNEL_SMOOTHING_TIME_MS", 2000);
  static auto static_settings = ml::StaticWildfireSettings{
      false, ml::MaxChangeRateFilterSettings{datetime::Milliseconds(smoothing_time_ms)},
      ml::MaxChangeRateFilterSettings{datetime::Milliseconds(smoothing_time_ms)}, 56, ml::firesmoke::Variant::Tunnel};

  auto tunnel_firesmoke_workload =
      std::make_shared<ml::TunnelFiresmokeWorkload>(name_, cuda_parameters, static_settings);

  workload = tunnel_firesmoke_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::TunnelFiresmokeSettingsAdapter>(tunnel_firesmoke_workload);
}

}