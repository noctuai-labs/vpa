#pragma once

#include <nct_core/ml/model_runner.hpp>
#include <nct_core/frames/frames.hpp>
#include <nct_core/ml/model_instance.hpp>

namespace nct::ml {

using AppearanceAnomalyScore = float;

class AAppearanceAnomalyModelRunner : public AModelRunner {
 public:
  explicit AAppearanceAnomalyModelRunner(std::unique_ptr<IModelInstance> &&model_instance)
      : model_instance(std::move(model_instance)) {}

  virtual std::vector<AppearanceAnomalyScore> classify(const frames::IBatchedFrames &batched_frames) = 0;

 protected:
  std::unique_ptr<IModelInstance> model_instance;
};

}