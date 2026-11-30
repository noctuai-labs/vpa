#include "nct_action_classification/action_classification_plugin.hpp"
#include "nct_action_classification/action_classification_workload.hpp"
#include "nct_action_classification/settings_adapter.hpp"

#include "nct_deepstream/batch_buffer.hpp"
#include <nct_plugin_common/synchronous_workload_runner.hpp>

#include <nct_core/packing.hpp>

namespace nct::gstreamer::plugin {

ActionClassificationPlugin::ActionClassificationPlugin() : AnalyticPlugin(nct::AnalyticPlugin::ActionClassification) {}

void ActionClassificationPlugin::initialize() {
  auto action_cls_workload = std::make_shared<ml::ActionClassificationWorkload>(name_, cuda_parameters);

  workload = action_cls_workload;
  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
  settings_adapter = std::make_unique<nct::plugin::ActionClassificationSettingsAdapter>(action_cls_workload);
}

}