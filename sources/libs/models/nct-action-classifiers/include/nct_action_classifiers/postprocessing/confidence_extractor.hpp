#pragma once
#include <nct_core/ml/tasks/action_recognition.hpp>

namespace nct::ml::har {

class ConfidenceExtractor {
 public:
  [[nodiscard]] std::vector<ActionScores> extract_scores(const Tensor2D<float>& model_output, int batch_size) const;

 private:
  [[nodiscard]] ActionScores extract_scores(const Tensor1D<float>& model_output) const;
};

}