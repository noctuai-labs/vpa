#pragma once

#include "nct_pose_estimators/trt_pose/model_config.hpp"
#include "postprocesing_params.hpp"

#include <nct_core/ml/tensor.hpp>
#include <nct_core/ml/tasks/pose_estimation.hpp>

namespace nct::ml::pose {

class SkeletonsFilter {
 public:
  [[nodiscard]] std::vector<Skeletons> run(const std::vector<Skeletons> &skeletons,
                                           const std::vector<PostprocessingParams> &params) const;
 private:

  [[nodiscard]] Skeletons filter_skeletons(const Skeletons &skeletons,
                                           const PostprocessingParams &params) const;

};
}