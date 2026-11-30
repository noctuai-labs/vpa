#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include "tensor_shape_validator.hpp"
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::pose {

class PartsConnector {
 public:
  explicit PartsConnector(const TRTPoseModelConfig &model_config = {},
                          const TRTPosePostprocessingConfig &postprocessing_config = {});

  ~PartsConnector();

  void run(int batch_size,
           const Tensor4D<int> &connections,
           const Tensor2D<int> &counts,
           const Tensor2D<int> &topology,
           Tensor1D<int> &object_counts,
           Tensor3D<int> &objects) const;
 private:
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
  TensorShapeValidator validator_;
  void *workspace;
  size_t workspace_size;
};
}