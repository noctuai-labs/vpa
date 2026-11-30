#pragma once
#include "nct_core/ml/tasks/fall_detection.hpp"

namespace nct::ml {

class FallScoreInterpreter {
 public:
  PostureStatus interpret(const ml::FallScore score, const float threshold) {
    return (score >= threshold) ? PostureStatus::FALLEN : PostureStatus::NOT_FALLEN;
  }
};
}