#pragma once
#include <nct_core/ml/tasks/action_recognition.hpp>
#include <nct_core/ml/model_instance.hpp>
#include "preprocessing/sequence_normalizer.hpp"
#include "postprocessing/confidence_extractor.hpp"

#include <nct_settings/analytics/model.hpp>

namespace nct::ml::har {

class StGcnModelRunner : public AActionClassifierModelRunner {
 public:
  explicit StGcnModelRunner(std::unique_ptr<IModelInstance>&& model_instance, const settings::Model& model_settings);

  std::vector<ActionScores> run(const SequenceReferences &sequences) override;

 private:
  static constexpr int NUM_CLASSES = 5;
  static Tensor4D<float> create_input_tensor(const settings::Model& model_settings);
  static Tensor2D<float> create_output_tensor(const settings::Model& model_settings);

  Tensor4D<float> input_sequences_;
  Tensor2D<float> output_scores_;
  DefaultModelIOBuffers model_io_buffers_;
  SequenceNormalizer sequence_normalizer_;
  ConfidenceExtractor confidence_extractor_;

  void sync_to_gpu();
  void sync_to_cpu();
};
}