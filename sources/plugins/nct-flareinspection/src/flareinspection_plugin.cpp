#include "nct_flareinspection/flareinspection_plugin.hpp"
#include "nct_flareinspection/flareinspection_workload.hpp"
#include "nct_flareinspection/settings_adapter.hpp"

#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

namespace nct::gstreamer::plugin {

FlareinspectionPlugin::FlareinspectionPlugin() : AnalyticPlugin(nct::AnalyticPlugin::FlareInspection) {}

void FlareinspectionPlugin::initialize() {
  auto flareinspection_workload =
      std::make_shared<ml::FlareinspectionWorkload>(name_, cuda_parameters, ml::StaticFlareinspectionSettings{});
  workload = flareinspection_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::FlareinspectionSettingsAdapter>(flareinspection_workload);
}

}