#pragma once
#include "nct_core/ml/model_runner.hpp"
#include "nct_core/ml/model_instance.hpp"
#include "nct_core/frames/frames.hpp"

namespace nct::ml {

struct PPEScore {
  float hat_equipped_probability;
  float vest_equipped_probability;
};

class APPEClassifier : public AModelRunner {
 public:
  explicit APPEClassifier(std::unique_ptr<IModelInstance> &&model_instance)
      : model_instance_(std::move(model_instance)) {}

  virtual std::vector<PPEScore> classify(frames::IBatchedFrames &batched_frames) = 0;

 protected:
  std::unique_ptr<IModelInstance> model_instance_;
};
}