#include "nct_firesmoke_classifers/model_factories.hpp"
#include <nct_settings/analytics/model.hpp>

#include "efficientnet_b1/model_runner.hpp"
#include "nct_firesmoke_classifers/efficientnet_b1/cams_model_runner.hpp"
#include <nct_tensorrt/dynamic_batch_model_instance.hpp>

#include <nct_core/packing.hpp>
#include <nct_core/utils/filesystem.hpp>
#include "logging.hpp"

namespace nct::ml::firesmoke {

struct SolutionConfigPaths {
  std::string first_step;
  std::optional<std::string> second_step;
};

struct SolutionModelSettings {
  settings::Model first_step;
  std::optional<settings::Model> second_step;
};

const std::map<Variant, SolutionConfigPaths> CONFIGURATIONS = {
    {Variant::Standard,
     SolutionConfigPaths{PackingHelper::get_model_conf_abs_path("fire-smoke/first_stage/standard.json"),
                         PackingHelper::get_model_conf_abs_path("fire-smoke/second_stage/standard.json")}},
    {Variant::Tunnel,
     SolutionConfigPaths{PackingHelper::get_model_conf_abs_path("fire-smoke/first_stage/tunnel.json")}},
    {Variant::Wildfire,
     SolutionConfigPaths{PackingHelper::get_model_conf_abs_path("fire-smoke/second_stage/wildfire.json")}}};

std::optional<SolutionModelSettings> get_model_settings(Variant variant) {
  const auto model_config_it = CONFIGURATIONS.find(variant);

  if (model_config_it == CONFIGURATIONS.end()) {
    Log::error(LOG_TAG, fmt::format("Could not find configuration for model: {}", variant));
    return std::nullopt;
  }

  static settings::ModelSettingsSerializer model_settings_serializer;
  const auto &first_step_path = model_config_it->second.first_step;
  const auto &second_step_path = model_config_it->second.second_step;

  auto first_step_model_settings = model_settings_serializer.from_json_string(Filesystem::read_string(first_step_path));

  auto second_step_model_settings =
      (second_step_path) ? model_settings_serializer.from_json_string(Filesystem::read_string(*second_step_path))
                         : std::nullopt;

  return SolutionModelSettings{*first_step_model_settings, second_step_model_settings};
}

std::unique_ptr<AFiresmokeClassifier> ClassifierFactory::create(CUDAParameters &cuda_parameters, Variant variant) {
  const auto model_settings = get_model_settings(variant);

  if (!model_settings) {
    Log::error(LOG_TAG, fmt::format("Did not found requested model configuration"));
    return nullptr;
  }

  switch (variant) {
    case Variant::Standard:
    case Variant::Tunnel: {
      const auto &second_step_model_settings = model_settings->second_step;

      if (!second_step_model_settings) {
        Log::error(LOG_TAG, fmt::format("Requested configuration: {}, doest not have a second step", variant));
      }
      return std::make_unique<efficientnetB1::EfficientNetB1ModelRunner>(
          create_model_instance(cuda_parameters, variant), second_step_model_settings->resolution,
          second_step_model_settings->get_max_batch_size());
    }
    case Variant::Wildfire: {
      const auto &second_step_model_settings = model_settings->first_step;  // wildfire has only first step

      return std::make_unique<efficientnetB1::EfficientnetPytorchModelRunner>(
          create_model_instance(cuda_parameters, variant));
    }
  }
  const auto &second_step_model_settings = model_settings->second_step;

  if (!second_step_model_settings) {
    Log::error(LOG_TAG, fmt::format("Requested configuration: {}, doest not have a second step", variant));
  }

  return std::make_unique<efficientnetB1::EfficientNetB1ModelRunner>(create_model_instance(cuda_parameters, variant),
                                                                     second_step_model_settings->resolution,
                                                                     second_step_model_settings->get_max_batch_size());
}

std::unique_ptr<IModelInstance> ClassifierFactory::create_model_instance(CUDAParameters &cuda_parameters,
                                                                         Variant variant) {
  const auto model_settings = get_model_settings(variant);

  if (!model_settings) {
    Log::error(LOG_TAG, fmt::format("Did not found requested model configuration"));
    return nullptr;
  }

  switch (variant) {
    case Variant::Standard:
    case Variant::Tunnel: {
      const auto &second_step_model_settings = model_settings->second_step;

      if (!second_step_model_settings) {
        Log::error(LOG_TAG, fmt::format("Requested configuration: {}, doest not have a second step", variant));
      }

      return create_trt_model_instance(cuda_parameters, *second_step_model_settings);
    }
    case Variant::Wildfire: {
      const auto &second_step_model_settings = model_settings->first_step;

      return create_trt_model_instance(cuda_parameters, second_step_model_settings);
    }
  }
  return nullptr;
}

std::unique_ptr<AFireSmokeCAMSClassifier> CAMClassifierFactory::create(CUDAParameters &cuda_parameters,
                                                                       Variant variant) {
  const auto model_settings = get_model_settings(variant);

  if (!model_settings) {
    Log::error(LOG_TAG, fmt::format("Did not found requested model configuration: {}", variant));
    return nullptr;
  }

  const auto &first_step_model_settings = model_settings->first_step;

  switch (variant) {
    case Variant::Standard:
      return std::make_unique<CAMSModelRunner>(create_trt_model_instance(cuda_parameters, first_step_model_settings));
    case Variant::Tunnel:
      return std::make_unique<CamsV2ModelRunner>(create_trt_model_instance(cuda_parameters, first_step_model_settings));
    default:
      return nullptr;
  }
}

std::unique_ptr<IModelInstance> CAMClassifierFactory::create_model_instance(CUDAParameters &cuda_parameters,
                                                                            Variant variant) {
  const auto model_settings = get_model_settings(variant);

  if (!model_settings) {
    Log::error(LOG_TAG, fmt::format("Did not found requested model configuration: {}", variant));
    return nullptr;
  }

  const auto &first_step_model_settings = model_settings->first_step;

  return create_trt_model_instance(cuda_parameters, first_step_model_settings);
}

std::unique_ptr<IModelInstance> TRTModelInstanceFactory::create_trt_model_instance(
    CUDAParameters &cuda_parameters, const settings::Model &model_settings) {
  return std::make_unique<tensorrt::DynamicBatchModelInstance>(model_settings, cuda_parameters);
}
}