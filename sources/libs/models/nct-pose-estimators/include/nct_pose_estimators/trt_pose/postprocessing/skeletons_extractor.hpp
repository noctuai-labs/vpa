#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include "tensor_shape_validator.hpp"
#include <nct_core/ml/tensor.hpp>
#include <nct_core/ml/tasks/pose_estimation.hpp>
#include "extracted_skeleton.hpp"

namespace nct::ml::pose {

class SkeletonsExtractor {
 public:
  explicit SkeletonsExtractor(const TRTPoseModelConfig &model_config = {},
                              const TRTPosePostprocessingConfig &postprocessing_config = {});

  [[nodiscard]] std::vector<Skeletons> run(int batch_size,
                                           const Tensor4D<float> &normalized_peaks,
                                           const Tensor3D<int> &objects,
                                           const Tensor1D<int> &object_counts,
                                           const Tensor3D<float> &peak_confidences) const;
 private:

  [[nodiscard]] Skeletons run_on_single_frame(const Tensor3D<float> &normalized_peaks,
                                              const Tensor2D<int> &objects,
                                              const int &object_counts,
                                              const Tensor2D<float> &peak_confidences) const;
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
  TensorShapeValidator validator_;
};
}