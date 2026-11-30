#pragma once

#include <nct_core/ml/model_instance.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_settings/analytics/model.hpp>

#include <memory>

namespace nct::ml::tensorrt {

class ModelInstanceFactory {
 public:
  static std::unique_ptr<IModelInstance> create_trt_model_instance(CUDAParameters &cuda_parameters,
                                                                   const settings::Model &model_settings);
};
}