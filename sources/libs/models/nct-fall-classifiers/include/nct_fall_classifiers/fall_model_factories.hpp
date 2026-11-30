#pragma once

#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/ml/tasks/fall_detection.hpp>
#include <nct_settings/analytics/model.hpp>
#include <nct_tensorrt/model_instance_factory.hpp>
#include "variants.hpp"

namespace nct::ml::fall_detection {

class FallClassifierModelRunnerFactory : private tensorrt::ModelInstanceFactory {
 public:
  static std::unique_ptr<AFallClassifier> create(CUDAParameters &cuda_parameters, const std::string &variant);
  static std::unique_ptr<IModelInstance> create_model_instance(CUDAParameters &cuda_parameters,
                                                               const std::string &variant);
};
}