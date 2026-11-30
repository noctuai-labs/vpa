#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include "tensor_shape_validator.hpp"
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::pose {

class PeakRefiner {
 public:
  explicit PeakRefiner(const TRTPoseModelConfig &model_config = {},
                       const TRTPosePostprocessingConfig &postprocessing_config = {});

  void run(int batch_size,
           const Tensor2D<int> &counts,
           const Tensor4D<int> &peaks,
           const Tensor4D<float> &cmap,
           Tensor4D<float> &normalized_peaks) const;

 private:
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
  TensorShapeValidator validator_;
};

}