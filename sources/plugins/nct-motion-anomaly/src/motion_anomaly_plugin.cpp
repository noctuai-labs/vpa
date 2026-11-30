#include "nct_motion_anomaly/motion_anomaly_plugin.hpp"
#include "nct_motion_anomaly/settings_adapter.hpp"
#include "nct_motion_anomaly/motion_anomaly_workload.hpp"
#include <nct_plugin_common/synchronous_workload_runner.hpp>

#include <nct_deepstream/batch_buffer.hpp>

namespace nct::gstreamer::plugin {

MotionAnomalyPlugin::MotionAnomalyPlugin() : AnalyticPlugin(nct::AnalyticPlugin::MotionAnomaly) {}

void MotionAnomalyPlugin::initialize() {
  StaticMotionAnomalySettings static_settings;
  static_settings.anomaly_threshold = 2.46f;  // This hold load from analytics.json in the future

  workload = std::make_shared<MotionAnomalyWorkload>(name_, static_settings);
  workload_runner =
      std::make_unique<nct::SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
}
}