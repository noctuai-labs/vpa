#pragma once

#include "nct_tensorrt/dynamic_trt_engine.hpp"
#include "nct_settings/analytics/model.hpp"
#include "optimization_configurator.hpp"
#include "dynamic_profile_selector.hpp"

namespace nct::ml::tensorrt {

/**
 * A TensorRT model instance class for model with explicit (constant) batch size.
 */
class DynamicBatchModelInstance : public IModelInstance {
 public:
  explicit DynamicBatchModelInstance(const settings::Model& model_settings, const CUDAParameters& cuda_parameters);

  void run(IModelIOBuffers &io_buffers, int batch_size) override;

 private:
  std::vector<DynamicTRTEngine> engines_;
  DynamicProfileSelector profile_selector_;
};

}