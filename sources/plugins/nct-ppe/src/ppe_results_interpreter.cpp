#include "ppe_results_interpreter.hpp"
#include "nct_core/ml/score_interpreter.hpp"

namespace nct::ml {

PPEResult PPEResultInterpreter::interpret(const PPEScore &score, const PPESettings &settings) const {
  auto hat_status =
      ScoreInterpreter::evaluate_presence_positive(score.hat_equipped_probability, settings.hat_threshold);

  auto vest_status =
      ScoreInterpreter::evaluate_presence_positive(score.vest_equipped_probability, settings.vest_threshold);

  return PPEResult{
      hat_status,
      score.hat_equipped_probability,
      vest_status,
      score.vest_equipped_probability,
  };
}

}
