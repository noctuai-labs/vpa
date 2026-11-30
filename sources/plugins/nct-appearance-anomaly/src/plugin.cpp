#include "nct_appearance_anomaly/plugin.hpp"
#include "nct_appearance_anomaly/settings_adapter.hpp"
#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

#include <nct_core/packing.hpp>

namespace nct::gstreamer::plugin {

AppearanceAnomalyPlugin::AppearanceAnomalyPlugin() : AnalyticPlugin(nct::AnalyticPlugin::AppearanceAnomaly) {}

void AppearanceAnomalyPlugin::initialize() {
  static auto model_settings_reader =
      settings::FileSettingsReader<settings::Model>(std::make_unique<settings::JSONModelSerializer>());

  static auto threshold_settings_reader =
      settings::FileSettingsReader<settings::ThresholdMap>(std::make_unique<settings::JSONThresholdMapSerializer>());

  auto internal_settings = nct::StaticAppearanceAnomalySettings{nct::datetime::Seconds(5), 0.8306679511070252f};

  auto appearance_anomaly_workload =
      std::make_shared<AppearanceAnomalyWorkload>(name_, cuda_parameters, internal_settings);

  workload = appearance_anomaly_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::AppearanceAnomalySettingsAdapter>(appearance_anomaly_workload);
}
}