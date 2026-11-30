#include "nct_falldetection_cls/falldetection_plugin.hpp"
#include "nct_falldetection_cls/settings_adapter.hpp"
#include "nct_falldetection_cls/falldetection_workload.hpp"

#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

namespace nct::gstreamer::plugin {

FallDetectionPlugin::FallDetectionPlugin() : AnalyticPlugin(nct::AnalyticPlugin::FallDetectionCls) {}

void FallDetectionPlugin::initialize() {
  auto fall_detection_workload = std::make_shared<ml::FallDetectionWorkload>(name_, cuda_parameters);
  workload = fall_detection_workload;

  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());

  settings_adapter = std::make_unique<nct::plugin::FallDetectionSettingsAdapter>(fall_detection_workload);
}

}