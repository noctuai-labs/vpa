#include "nct_bed_exit/bed_exit_plugin.hpp"
#include "nct_bed_exit/settings_adapter.hpp"
#include "nct_bed_exit/bed_exit_workload.hpp"

#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

namespace nct::gstreamer::plugin {

BedExitPlugin::BedExitPlugin() : AnalyticPlugin(nct::AnalyticPlugin::BedExit) {}

void BedExitPlugin::initialize() {
  auto bed_exit_workload = std::make_shared<ml::BedExitWorkload>(name_, cuda_parameters);

  workload = bed_exit_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::BedExitSettingsAdapter>(bed_exit_workload);
}

}