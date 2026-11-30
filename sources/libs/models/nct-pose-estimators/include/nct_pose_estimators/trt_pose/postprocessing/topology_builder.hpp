#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::pose {

class TopologyBuilder {
 public:
  explicit TopologyBuilder(const TRTPoseModelConfig &model_config = {},
                           const TRTPosePostprocessingConfig &postprocessing_config = {});

  [[nodiscard]] Tensor2D<int> build_topology() const;
 private:
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
};

}