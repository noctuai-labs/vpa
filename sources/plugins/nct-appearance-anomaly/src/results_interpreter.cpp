#include "nct_appearance_anomaly/results_interpreter.hpp"

namespace nct {

AppearanceAnomalyResultInterpreter::AppearanceAnomalyResultInterpreter(float threshold) :
  threshold_(threshold) {
}

AppearanceAnomalyResult AppearanceAnomalyResultInterpreter::interpret(float score) const {
  auto status = score > threshold_ ? ml::DetectionStatus::DETECTED : ml::DetectionStatus::NOT_DETECTED;
  return AppearanceAnomalyResult{status, score};
}

}
