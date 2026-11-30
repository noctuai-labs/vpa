#include "nct_ppe_classifiers/model_runner_factory.hpp"
#include "hat_vest_classifier/model_runner.hpp"
#include <nct_tensorrt/dynamic_batch_model_instance.hpp>
#include <nct_settings/analytics/model.hpp>

#include <nct_core/packing.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::ml {

settings::Model get_model_settings() {
  const settings::ModelSettingsSerializer serialzier;
  const auto json_string = Filesystem::read_string(PackingHelper::get_model_conf_abs_path("ppe/standard.json"));

  auto model_settings = serialzier.from_json_string(json_string);

  if (!model_settings) {
    Log::error("Failed to read PPE classifier model settings");
    throw NoctuaiError("Failed to read PPE classifier model settings");
  }

  return *model_settings;
}

std::unique_ptr<APPEClassifier> PPEClassifierModelFactory::create(CUDAParameters &cuda_parameters) {
  const auto model_config = get_model_settings();

  return std::make_unique<ppe::HatVestPPEModelRunner>(create_trt_model_instance(cuda_parameters, model_config));
}

std::unique_ptr<IModelInstance> PPEClassifierModelFactory::create_model_instance(CUDAParameters &cuda_parameters) {
  const auto model_config = get_model_settings();

  return create_trt_model_instance(cuda_parameters, model_config);
}

}
