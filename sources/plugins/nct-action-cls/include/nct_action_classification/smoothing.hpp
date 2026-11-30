#pragma once
#include <nct_plugin_common/temporal_state.hpp>
#include <nct_core/ml/tasks/pose_estimation.hpp>
#include <nct_core/ml/tasks/action_recognition.hpp>

namespace nct::ml {

class ActionScoreFilter : public IProcessor<ActionScores, ActionScores> {
 public:
  void update(const ActionScores &val) override {
    scores_ = ActionScores(scores_.standing * current_res_weight + val.standing * smoothing_weight,
                           scores_.walking * current_res_weight + val.walking * smoothing_weight,
                           scores_.running * current_res_weight + val.running * smoothing_weight,
                           scores_.falling * current_res_weight + val.falling * smoothing_weight,
                           scores_.fighting * current_res_weight + val.fighting * smoothing_weight);
  }

  const ActionScores &value() const override { return scores_; }

 private:
  ActionScores scores_;
  float smoothing_weight = 0.9f;
  float current_res_weight = 1.0f - smoothing_weight;
};

using ActionScoreFilterBlock = TemporalState<ActionScoreFilter, ActionScores, ActionScores>;
}