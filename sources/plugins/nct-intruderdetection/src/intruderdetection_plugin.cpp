#include "nct_intruderdetection/intruderdetection_plugin.hpp"
#include "nct_intruderdetection/intruderdetection_workload.hpp"
#include "nct_intruderdetection/settings_adapter.hpp"
#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

namespace nct::gstreamer::plugin {

IntruderDetectionPlugin::IntruderDetectionPlugin() : AnalyticPlugin(nct::AnalyticPlugin::IntruderDetection) {}

void IntruderDetectionPlugin::initialize() {
  auto intruderdetection_workload =
      std::make_shared<ml::IntruderdetectionWorkload>(name_, cuda_parameters, ml::StaticIntruderDetectionSettings{});
  workload = intruderdetection_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::IntruderdetectionSettingsAdapter>(intruderdetection_workload);
}

}