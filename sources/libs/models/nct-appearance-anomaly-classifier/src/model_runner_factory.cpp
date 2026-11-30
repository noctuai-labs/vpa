#include "nct_appearance_anomaly_classifier/model_runner_factory.hpp"
#include "nct_appearance_anomaly_classifier/score_predictor.hpp"

#include <nct_tensorrt/dynamic_batch_model_instance.hpp>
#include <nct_core/packing.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::ml {

std::unique_ptr<AAppearanceAnomalyModelRunner> AppearanceAnomalyModelRunnerFactory::create(
    CUDAParameters &cuda_parameters) {
  const settings::ModelSettingsSerializer serializer;
  const auto json_content =
      Filesystem::read_string(PackingHelper::get_model_conf_abs_path("appearance-anomaly/mobilenetv2.json"));

  const auto model_settings = serializer.from_json(json_content);
  if (!model_settings) {
    Log::error("Could not deserialize model settings. [AppearanceAnomaly]");
    throw NoctuaiError("Could not deserializer model settings");
  }

  return std::make_unique<appearanceanomaly::ScorePredictor>(
      create_trt_model_instance(cuda_parameters, *model_settings), *model_settings.resolution,
      *model_settings.get_max_batch_size());
}

}