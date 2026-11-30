#include "nct_detector_plugin/detector_plugin.hpp"
#include "nct_detector_plugin/detector_workload.hpp"
#include "nct_detector_plugin/settings_adapter.hpp"

#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

#include <nct_core/packing.hpp>

namespace nct::gstreamer::plugin {

DetectorPlugin::DetectorPlugin() : AnalyticPlugin(nct::AnalyticPlugin::Detector) {}

void DetectorPlugin::initialize() {
  auto static_settings = settings::DetectorStaticSettings{0.4f, false, 15};

  auto detector_workload = std::make_shared<ml::DetectorWorkload>(name_, cuda_parameters, static_settings);

  workload = detector_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::DetectorSettingsAdapter>(detector_workload);
}
}