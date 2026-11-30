#include "nct_tensorrt/model_instance_factory.hpp"

#include "nct_tensorrt/dynamic_batch_model_instance.hpp"
#include <fmt/format.h>

namespace nct::ml::tensorrt {

constexpr std::string_view LOG_TAG = "TensorRT";

std::unique_ptr<IModelInstance> ModelInstanceFactory::create_trt_model_instance(CUDAParameters &cuda_parameters,
                                                                                const settings::Model &model_settings) {
  Log::info(LOG_TAG, fmt::format("Creating dynamic batch model instance for model: {}", model_settings.name));
  return std::make_unique<DynamicBatchModelInstance>(model_settings, cuda_parameters);
}

}