#pragma once
#include "nct_core/ml/model_runner.hpp"
#include "nct_core/ml/model_instance.hpp"
#include "nct_core/frames/frames.hpp"

namespace nct::ml {

using FallScore = float;

class AFallClassifier : public AModelRunner {
 public:
  explicit AFallClassifier(std::unique_ptr<IModelInstance>&& model_instance)
      : model_instance_(std::move(model_instance)) {}

  virtual std::vector<FallScore> classify(const frames::IBatchedFrames& batched_frames) = 0;

 protected:
  std::unique_ptr<IModelInstance> model_instance_;
};

}