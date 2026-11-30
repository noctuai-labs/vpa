#include "nct_action_classifiers/postprocessing/confidence_extractor.hpp"
#include <numeric>
#include <algorithm>

namespace nct::ml::har {

std::vector<ActionScores> ConfidenceExtractor::extract_scores(const Tensor2D<float> &model_output,
                                                              int batch_size) const {
  auto result = std::vector<ActionScores>();
  result.reserve(batch_size);

  for (int i = 0; i < batch_size; i++) {
    result.push_back(
        extract_scores(model_output[i])
    );
  }
  return result;
}

ActionScores ConfidenceExtractor::extract_scores(const Tensor1D<float> &model_output) const {
  if (model_output.shape() != std::array<int, 1> {ActionScores::NUM_CLASSES}) {
    throw InvalidArgument("Model output for single result must be a size of 5");
  }

  Log::info("ACTION", fmt::format("{} {} {} {} {}", model_output[0],  model_output[1],  model_output[2],  model_output[3],  model_output[4]));
  double exp_sum = 0.0;
  for (auto i = 0; i < ActionScores::NUM_CLASSES; i++) {
    exp_sum += std::exp(double(model_output[i]));
  }

  exp_sum = std::max(exp_sum, 0.00001);

  Log::info(fmt::format("{} {} {} {} {}",       std::exp(model_output[3]) / exp_sum,
                        std::exp(model_output[4]) / exp_sum,
                        std::exp(model_output[2]) / exp_sum,
                        std::exp(model_output[0]) / exp_sum,
                        std::exp(model_output[1]) / exp_sum));

  return ActionScores(
      std::exp(model_output[3]) / exp_sum,
      std::exp(model_output[4]) / exp_sum,
      std::exp(model_output[2]) / exp_sum,
      std::exp(model_output[0]) / exp_sum,
      std::exp(model_output[1]) / exp_sum
  );
}
}