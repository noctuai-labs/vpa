#include "ppe_plugin.hpp"
#include "ppe_workload.hpp"
#include <nct_settings/analytics/model.hpp>
#include "settings_adapter.hpp"
#include <nct_deepstream/batch_buffer.hpp>
#include <nct_plugin_common/synchronous_workload_runner.hpp>

namespace nct::gstreamer::plugin {

PPEPlugin::PPEPlugin() : AnalyticPlugin(nct::AnalyticPlugin::PPE) {}

void PPEPlugin::initialize() {
  auto internal_settings =
      nct::ml::StaticPPESettings{nct::datetime::Seconds(5), ExpandParameters{0.05, 0.05, 0.0, 0.05},
                                 ConditionalCropParameters{2.0, 0.0, 0.0, 0.3}};

  auto ppe_workload = std::make_shared<ml::PPEWorkload>(name_, cuda_parameters, internal_settings);
  workload = ppe_workload;
  workload_runner =
      std::make_unique<nct::SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());

  settings_adapter = std::make_unique<nct::plugin::PPESettingsAdapter>(ppe_workload);
}
}
