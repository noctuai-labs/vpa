#pragma once
#include "nct_core/ml/tasks/firesmoke.hpp"
#include "nct_core/ml/smoothing/score_filter.hpp"

namespace nct::ml {

class FiresmokeFilter {
 public:
  explicit FiresmokeFilter(MaxChangeRateFilterSettings fire_settings = {datetime::Milliseconds(2000)},
                           MaxChangeRateFilterSettings smoke_settings = {datetime::Milliseconds(2000)}) :
      smoke_filter_(smoke_settings), fire_filter_(fire_settings) {

  }

  void update(const FiresmokeScore &score, datetime::Timestamp now) {
    smoke_filter_.add_sample(score.smoke, now);
    fire_filter_.add_sample(score.fire, now);
  }

  [[nodiscard]] FiresmokeScore get() const {
    return FiresmokeScore{
        fire_filter_.get_value(),
        smoke_filter_.get_value()
    };
  }

 private:
  MaxChangeRateFilter fire_filter_;
  MaxChangeRateFilter smoke_filter_;
};

}
