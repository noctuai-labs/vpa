#include "nct_action_classifiers/st_gcn.hpp"

namespace nct::ml::har {

StGcnModelRunner::StGcnModelRunner(std::unique_ptr<IModelInstance> &&model_instance,
                                   const settings::Model& model_settings) :
    AActionClassifierModelRunner(std::move(model_instance)),
    input_sequences_(create_input_tensor(model_settings)),
    output_scores_(create_output_tensor(model_settings)),
    model_io_buffers_(DefaultModelIOBuffers({input_sequences_, output_scores_})) {

}

std::vector<ActionScores> StGcnModelRunner::run(const SequenceReferences &sequences) {
  const auto batch_size = sequences.size();

  sequence_normalizer_.normalize(sequences, input_sequences_);
  sync_to_gpu();
  model_instance_->run(model_io_buffers_, batch_size);
  sync_to_cpu();
  return confidence_extractor_.extract_scores(output_scores_, batch_size);
}

void StGcnModelRunner::sync_to_gpu() {
  input_sequences_.to_gpu();
}

void StGcnModelRunner::sync_to_cpu() {
  output_scores_.to_cpu();
}

Tensor4D<float> StGcnModelRunner::create_input_tensor(const settings::Model& model_settings) {
  const auto& input_shape = model_settings.input_shape;

  if (input_shape.size() != 5) {
    throw InvalidArgument("Expected model input to be 5 dimensional shape");
  }

  return Tensor4D<float>(
      model_settings.get_max_batch_size(),
      input_shape[1],
      input_shape[2],
      input_shape[3]
  );
}


Tensor2D<float> StGcnModelRunner::create_output_tensor(const settings::Model& model_settings) {
  return Tensor2D<float>(
      model_settings.get_max_batch_size(),
      NUM_CLASSES
  );
}
}