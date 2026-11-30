#pragma once
#include "nct_core/ml/common/detection_status.hpp"
#include <type_traits>

namespace nct::ml {

class ScoreInterpreter {
 public:
  template <class T>
  static DetectionStatus evaluate_presence_positive(T score, T lower_threshold, T high_threshold) {
    static_assert(std::is_arithmetic_v<T>, "Non arithmetic value provided for template");

    if (score <= lower_threshold) return DetectionStatus::NOT_DETECTED;
    if (score >= high_threshold) return DetectionStatus::DETECTED;
    return DetectionStatus::NOT_SURE;
  }

  template <class T>
  static DetectionStatus evaluate_presence_positive(T score, T threshold) {
    static_assert(std::is_arithmetic_v<T>, "Non arithmetic value provided for template");

    if (score >= threshold) return DetectionStatus::DETECTED;
    return DetectionStatus::NOT_DETECTED;
  }
};
}