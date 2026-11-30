#pragma once

#include "nct_core/ml/model_runner.hpp"
#include "nct_core/ml/model_instance.hpp"
#include "nct_core/geometry/primitives.hpp"
#include "nct_core/frames/frames.hpp"

namespace nct::ml {

struct FiresmokeScore {
  float fire{0.f};
  float smoke{0.f};
  std::optional<AbsoluteBox> suspected_box{std::nullopt};

  friend std::ostream &operator<<(std::ostream &os, const FiresmokeScore &score) {
    os << "{ fire: " << score.fire << " , smoke: " << score.smoke << ' ';
    if (score.suspected_box) {
      os << "suspected_box: " << *score.suspected_box << ' ';
    }

    os << "}";
    return os;
  }
};

class AFiresmokeClassifier : public AModelRunner {
 public:
  explicit AFiresmokeClassifier(std::unique_ptr<IModelInstance> &&model_instance)
      : AModelRunner(), model_instance_(std::move(model_instance)) {}

  virtual void classify(const frames::IBatchedFrames &batched_frames,
                        std::vector<FiresmokeScore> &result_scores_out) = 0;

 protected:
  std::unique_ptr<IModelInstance> model_instance_;
};

class AFireSmokeCAMSClassifier : public AModelRunner {
 public:
  explicit AFireSmokeCAMSClassifier(std::unique_ptr<IModelInstance> &&model_instance)
      : AModelRunner(), model_instance_(std::move(model_instance)) {}

  virtual std::vector<FiresmokeScore> classify(frames::IBatchedFrames &batched_frames) = 0;

 protected:
  std::unique_ptr<IModelInstance> model_instance_;
};

}