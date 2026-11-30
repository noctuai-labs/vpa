#pragma once

#include <nct_core/ml/tasks/appearance_anomaly.hpp>
#include <nct_core/ml/smoothing/score_filter.hpp>
#include <nct_plugin_common/temporal_state.hpp>

namespace nct::ml {

class AppearanceAnomalyFilter : public IProcessor<AppearanceAnomalyScore, AppearanceAnomalyScore> {
 public:
  AppearanceAnomalyFilter() = default;
  explicit AppearanceAnomalyFilter(float weight);

  void update(const AppearanceAnomalyScore &score) override;
  [[nodiscard]] const AppearanceAnomalyScore &value() const override;

 private:
  ml::ExponentialFilter<float> score_filter = ExponentialFilter(0.8f);
  AppearanceAnomalyScore current_score = score_filter.get_value();
};
}
