#pragma once

#include "nct_core/ml/tasks/firesmoke.hpp"
#include "nct_settings/analytics/firesmoke.hpp"
#include "nct_core/ml/score_interpreter.hpp"

namespace nct::ml {

class FiresmokeInterpreter {
 public:
  [[nodiscard]] FireSmokeTelemetry interpret(const FiresmokeScore &score, const FireSmokeSettings &settings,
                                             const Resolution &resolution) {
    std::optional<RelativeBox> suspected_box;
    if (score.suspected_box) {
      suspected_box = (*score.suspected_box) / resolution;
    }
    
    return FireSmokeTelemetry{ScoreInterpreter::evaluate_presence_positive(score.fire, settings.fire_threshold),
                              score.fire,
                              ScoreInterpreter::evaluate_presence_positive(score.smoke, settings.smoke_threshold),
                              score.smoke, suspected_box};
  }
};

}