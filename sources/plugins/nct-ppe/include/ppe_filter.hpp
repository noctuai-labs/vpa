#pragma once
#include <nct_core/ml/tasks/ppe.hpp>
#include <nct_core/ml/smoothing/score_filter.hpp>
#include <nct_plugin_common/temporal_state.hpp>

namespace nct::ml {

class PPEFilter : public IProcessor<PPEScore, PPEScore> {
 public:
  PPEFilter();

  void update(const ml::PPEScore &score, const datetime::Timestamp &timestamp) override;
  [[nodiscard]] const PPEScore &value() const override;

 private:
  static MaxChangeRateFilterSettings filter_settings_;
  static float hat_init_val;
  static float vest_init_val;

  MaxChangeRateFilter hat_filter;
  MaxChangeRateFilter vest_filter;

  PPEScore current_score{hat_filter.get_value(), vest_filter.get_value()};
};
}
