#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include "tensor_shape_validator.hpp"
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::pose {

class ScoreGraphBuilder {
 public:
  explicit ScoreGraphBuilder(const TRTPoseModelConfig &model_config = {},
                             const TRTPosePostprocessingConfig &postprocessing_config = {});

  void run(int batch_size,
           const Tensor4D<float> &paf,
           const Tensor2D<int> &counts,
           const Tensor4D<float> &normalized_peaks,
           const Tensor2D<int>& topology,
           Tensor4D<float>& score_graph) const;

 private:
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
  TensorShapeValidator validator_;
};
}