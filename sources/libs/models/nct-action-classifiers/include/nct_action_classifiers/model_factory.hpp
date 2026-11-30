#pragma once
#include <nct_core/ml/tasks/action_recognition.hpp>
#include <nct_core/utils/gpu_parameters.hpp>

namespace nct::ml::har {

class ModelFactory {
 public:
  static std::unique_ptr<AActionClassifierModelRunner> create(CUDAParameters &cuda_parameters);
  static std::unique_ptr<IModelInstance> create_model_instance(CUDAParameters &cuda_parameters);
};

}