#include "nct_action_classifiers/model_factory.hpp"
#include "nct_action_classifiers/st_gcn.hpp"
#include <nct_settings/analytics/model.hpp>
#include <nct_tensorrt/dynamic_batch_model_instance.hpp>

#include <nct_core/packing.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::ml::har {

const auto ST_GCN_CONFIG_PATH = PackingHelper::get_model_conf_abs_path("action-classifiers/st_gcn.json");

settings::Model get_st_gcn_model_settings() {
  const settings::ModelSettingsSerializer serializer;
  const auto json_content = Filesystem::read_string(ST_GCN_CONFIG_PATH);

  const auto model_settings = serializer.from_json(json_content);
  if (!model_settings) {
    Log::error("Could not deserialize model settings. [ActionClassifier]");
    throw NoctuaiError("Could not deserializer model settings");
  }

  return *model_settings;
}

std::unique_ptr<AActionClassifierModelRunner> ModelFactory::create(CUDAParameters &cuda_parameters) {
  auto model_settings = get_st_gcn_model_settings();

  return std::make_unique<StGcnModelRunner>(create_model_instance(cuda_parameters), model_settings);
}

std::unique_ptr<IModelInstance> ModelFactory::create_model_instance(CUDAParameters &cuda_parameters) {
  auto model_settings = get_st_gcn_model_settings();

  return std::make_unique<tensorrt::DynamicBatchModelInstance>(model_settings, cuda_parameters);
}

}