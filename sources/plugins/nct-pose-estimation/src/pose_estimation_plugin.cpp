#include "pose_estimation_plugin.hpp"
#include "pose_estimation_workload.hpp"
#include "settings_adapter.hpp"
#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

namespace nct::gstreamer::plugin {

PoseEstimationPlugin::PoseEstimationPlugin() : AnalyticPlugin(nct::AnalyticPlugin::PoseEstimation) {}

void PoseEstimationPlugin::initialize() {
  auto pose_estimation_workload = std::make_shared<PoseEstimationWorkload>(name_, cuda_parameters);

  workload = pose_estimation_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::PoseEstimationSettingsAdapter>(pose_estimation_workload);
}
}
