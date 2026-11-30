#include "nct_fall_classifiers/fall_model_factories.hpp"
#include <nct_tensorrt/dynamic_trt_engine.hpp>
#include <nct_tensorrt/dynamic_batch_model_instance.hpp>
#include "binary_classifier.hpp"
#include <nct_settings/analytics/model.hpp>

#include <nct_core/packing.hpp>
#include <nct_core/utils/filesystem.hpp>
#include "logging.hpp"

namespace nct::ml::fall_detection {

struct ModelInfo {
  std::string model_config_path;
};

const std::map<std::string, ModelInfo> CONFIGURATIONS = {
    {"Default", ModelInfo{PackingHelper::get_model_conf_abs_path("fall-classifiers/hospitals.json")}},
    {"Standard", ModelInfo{PackingHelper::get_model_conf_abs_path("fall-classifiers/standard.json")}},
    {"Hospital", ModelInfo{PackingHelper::get_model_conf_abs_path("fall-classifiers/hospitals.json")}}};

std::optional<ModelInfo> get_config_for_variant(const std::string &variant) {
  if (!CONFIGURATIONS.contains(variant)) {
    Log::error(LOG_TAG, fmt::format("Could not find configuration for model variant: {}", variant));
    return std::nullopt;
  }

  return CONFIGURATIONS.at(variant);
}

settings::Model get_model_settings(const ModelInfo &model_info) {
  const settings::ModelSettingsSerializer serialzier;
  const auto json_string = Filesystem::read_string(model_info.model_config_path);

  auto model_settings = serialzier.from_json_string(json_string);
  if (!model_settings) {
    Log::error(LOG_TAG, fmt::format("Failed to load fall model settings, path: {}, content: [{}]",
                                    model_info.model_config_path, json_string));
    throw NoctuaiError("Failed to load fall model settings.");
  }

  return *model_settings;
}

std::unique_ptr<AFallClassifier> FallClassifierModelRunnerFactory::create(CUDAParameters &cuda_parameters,
                                                                          const std::string &variant) {
  const auto model_info = get_config_for_variant(variant);

  if (!model_info) {
    return nullptr;
  }

  const auto &model_settings = get_model_settings(*model_info);

  return std::make_unique<fall::BinaryClassifier>(create_trt_model_instance(cuda_parameters, model_settings),
                                                  model_settings.resolution, model_settings.get_max_batch_size());
}

std::unique_ptr<IModelInstance> FallClassifierModelRunnerFactory::create_model_instance(CUDAParameters &cuda_parameters,
                                                                                        const std::string &variant) {
  const auto model_info = get_config_for_variant(variant);
  if (!model_info) {
    return nullptr;
  }
  const auto &model_settings = get_model_settings(*model_info);

  return create_trt_model_instance(cuda_parameters, model_settings);
}

}