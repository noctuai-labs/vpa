#include "nct_pose_estimators/model_factory.hpp"
#include "nct_pose_estimators/trt_pose/model_runner.hpp"
#include <nct_settings/analytics/model.hpp>
#include <nct_tensorrt/dynamic_batch_model_instance.hpp>

#include <nct_core/packing.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::ml::pose {

const std::string TRT_POSE_CONFIG_PATH = PackingHelper::get_model_conf_abs_path("pose-estimators/trt_pose.json");

settings::Model get_trt_pose_model_settings() {
  const settings::ModelSettingsSerializer serializer;
  const auto json_string = Filesystem::read_string(TRT_POSE_CONFIG_PATH);

  auto model_config = serializer.from_json_string(json_string);

  if (!model_config) {
    Log::error("Failed to parse TRT Pose model configuration.");
    throw NoctuaiError("Failed to parse TRT pose model config");
  }

  return *model_config;
}

std::unique_ptr<APoseEstimationModelRunner> ModelFactory::create(nct::CUDAParameters &cuda_parameters) {
  auto model_settings = get_trt_pose_model_settings();

  return std::make_unique<TRTPoseEstimationModelRunner>(create_model_instance(cuda_parameters),
                                                        model_settings.get_max_batch_size(), TRTPoseModelConfig{},
                                                        TRTPosePostprocessingConfig{});
}

std::unique_ptr<IModelInstance> ModelFactory::create_model_instance(CUDAParameters &cuda_parameters) {
  auto model_settings = get_trt_pose_model_settings();

  return std::make_unique<tensorrt::DynamicBatchModelInstance>(model_settings, cuda_parameters);
}

}