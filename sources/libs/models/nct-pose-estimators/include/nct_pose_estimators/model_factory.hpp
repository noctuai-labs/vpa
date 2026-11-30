#pragma once
#include <nct_core/ml/tasks/pose_estimation.hpp>
#include <nct_core/utils/gpu_parameters.hpp>

namespace nct::ml::pose {

class ModelFactory {
 public:
  static std::unique_ptr<APoseEstimationModelRunner> create(nct::CUDAParameters &cuda_parameters);
  static std::unique_ptr<IModelInstance> create_model_instance(nct::CUDAParameters &cuda_parameters);
};
}