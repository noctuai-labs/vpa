#include "ppe_filter.hpp"
#include <nct_core/utils/env.hpp>

namespace nct::ml {

MaxChangeRateFilterSettings PPEFilter::filter_settings_ =
    MaxChangeRateFilterSettings{datetime::Milliseconds(EnvProvider::get("VPA_PPE_SMOOTHING_TIME_MS", 1000))};

float PPEFilter::hat_init_val = EnvProvider::get("VPA_PPE_HARD_HAT_STARTING_CONFIDENCE", 1.0f);
float PPEFilter::vest_init_val = EnvProvider::get("VPA_PPE_VEST_STARTING_CONFIDENCE", 1.0f);

void PPEFilter::update(const ml::PPEScore &score, const datetime::Timestamp &timestamp) {
  hat_filter.add_sample(score.hat_equipped_probability, timestamp);
  vest_filter.add_sample(score.vest_equipped_probability, timestamp);

  current_score = ml::PPEScore{hat_filter.get_value(), vest_filter.get_value()};
}

const PPEScore &PPEFilter::value() const { return current_score; }

PPEFilter::PPEFilter()
    : hat_filter(PPEFilter::filter_settings_, hat_init_val), vest_filter(PPEFilter::filter_settings_, vest_init_val) {}

}