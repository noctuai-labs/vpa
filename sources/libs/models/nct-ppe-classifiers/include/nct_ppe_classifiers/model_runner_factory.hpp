#pragma once

#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/ml/tasks/ppe.hpp>
#include <nct_tensorrt/model_instance_factory.hpp>

namespace nct::ml {

class PPEClassifierModelFactory : private tensorrt::ModelInstanceFactory {
 public:
  static std::unique_ptr<APPEClassifier> create(CUDAParameters &cuda_parameters);
  static std::unique_ptr<IModelInstance> create_model_instance(CUDAParameters &cuda_params);
};

}