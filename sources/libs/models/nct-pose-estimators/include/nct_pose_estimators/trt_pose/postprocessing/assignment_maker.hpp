#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include "tensor_shape_validator.hpp"
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::pose {

class AssignmentMaker {
 public:
  explicit AssignmentMaker(const TRTPoseModelConfig &model_config = {},
                           const TRTPosePostprocessingConfig &postprocessing_config = {});

  void run(int batch_size,
           const Tensor4D<float> &score_graph,
           const Tensor2D<int> &counts,
           const Tensor2D<int> &topology,
           Tensor4D<int> &connections) const;

  ~AssignmentMaker();
 private:
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
  TensorShapeValidator validator_;
  size_t workspace_size;
  void *workspace;
};
}