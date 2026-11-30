#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include "tensor_shape_validator.hpp"
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::pose {

class PeakFinder {
 public:
  explicit PeakFinder(const TRTPoseModelConfig &model_config = {},
                      const TRTPosePostprocessingConfig &postprocessing_config = {});

  void run(int batch_size,
           const Tensor4D<float> &cmap,
           Tensor2D<int> &counts,
           Tensor3D<float> &peak_confidences,
           Tensor4D<int> &peaks) const;
 private:
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
  TensorShapeValidator validator_;
};
}