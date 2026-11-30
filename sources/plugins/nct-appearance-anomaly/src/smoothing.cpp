#include "nct_appearance_anomaly/smoothing.hpp"

namespace nct::ml {

AppearanceAnomalyFilter::AppearanceAnomalyFilter(float weight) {
  score_filter = ExponentialFilter(weight);
}

void AppearanceAnomalyFilter::update(const AppearanceAnomalyScore &score) {
  score_filter.add_sample(score);
  current_score = score_filter.get_value();
}

const AppearanceAnomalyScore &AppearanceAnomalyFilter::value() const {
  return current_score;
}

}
