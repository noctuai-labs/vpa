#pragma once

#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/ml/tasks/firesmoke.hpp>
#include "variants.hpp"

namespace nct::ml::firesmoke {

class TRTModelInstanceFactory {
 public:
  static std::unique_ptr<IModelInstance> create_trt_model_instance(CUDAParameters &cuda_parameters,
                                                                   const settings::Model &model_settings);
};

class CAMClassifierFactory : private TRTModelInstanceFactory {
 public:
  static std::unique_ptr<AFireSmokeCAMSClassifier> create(CUDAParameters &cuda_parameters, Variant variant);
  static std::unique_ptr<IModelInstance> create_model_instance(CUDAParameters &cuda_parameters, Variant variant);
};

class ClassifierFactory : private TRTModelInstanceFactory{
 public:
  static std::unique_ptr<AFiresmokeClassifier> create(CUDAParameters &cuda_parameters, Variant variant);
  static std::unique_ptr<IModelInstance> create_model_instance(CUDAParameters &cuda_parameters, Variant variant);
};

}