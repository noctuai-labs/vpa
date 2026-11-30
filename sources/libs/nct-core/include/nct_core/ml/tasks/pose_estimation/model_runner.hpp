#pragma once
#include "nct_core/ml/model_runner.hpp"
#include "nct_core/ml/model_instance.hpp"
#include "nct_core/frames/frames.hpp"

#include "telemetry.hpp"

namespace nct::ml {

using Skeletons = std::vector<Skeleton>;

class APoseEstimationModelRunner : public AModelRunner {
 public:
  explicit APoseEstimationModelRunner(std::unique_ptr<IModelInstance> &&model_instance)
      : model_instance(std::move(model_instance)) {}

  virtual std::vector<Skeletons> estimate(const frames::IBatchedFrames &batched_frames) = 0;

 protected:
  std::unique_ptr<IModelInstance> model_instance;
};

}