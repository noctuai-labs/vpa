#pragma once
#include <nct_plugin_common/temporal_state.hpp>
#include <nct_core/ml/tasks/fall_detection.hpp>
#include <nct_core/ml/smoothing/score_filter.hpp>

namespace nct::ml {

class FallScoreFilter : public IProcessor<FallScore, FallScore> {
 public:
  void update(const FallScore &val, const datetime::Timestamp &) override { filter_.add_sample(val); }
  const FallScore &value() const override { return filter_.get_value(); }

 private:
  static constexpr float FILTER_WEIGHT = 0.8f;
  ExponentialFilter<FallScore> filter_ = ExponentialFilter(FILTER_WEIGHT, 0.0f);
};

using FallScoreSmoothingBlock = TemporalState<FallScoreFilter, FallScore, FallScore>;
}