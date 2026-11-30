#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::pose {

class TensorShapeValidator {
 public:

  explicit TensorShapeValidator(const TRTPoseModelConfig &model_config = {},
                                const TRTPosePostprocessingConfig &postprocessing_config = {});

  void check_cmap(const Tensor4D<float> &cmap, int batch_size) const;
  void check_paf(const Tensor4D<float> &paf, int batch_size) const;
  void check_peaks(const Tensor4D<int>& peaks, int batch_size) const;
  void check_normalized_peaks(const Tensor4D<float>& normalized_peaks, int batch_size) const;
  void check_peak_confidences(const Tensor3D<float>& peak_confidences, int batch_size) const;
  void check_score_graph(const Tensor4D<float>& score_graph, int batch_size) const;
  void check_connections(const Tensor4D<int>& connections, int batch_size) const;
  void check_objects(const Tensor3D<int>& objects, int batch_size) const;
  void check_counts(const Tensor2D<int>& counts, int batch_size) const;
  void check_object_counts(const Tensor1D<int>& object_counts, int batch_size) const;
  void check_topology(const Tensor2D<int>& topology) const;

  private:
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
};

class InvalidTensorShape : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};
}