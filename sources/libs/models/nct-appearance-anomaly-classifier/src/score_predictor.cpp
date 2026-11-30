#include "nct_appearance_anomaly_classifier/score_predictor.hpp"
#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/resizer.hpp>

namespace nct::ml::appearanceanomaly {

class ModelBuffersIO : public IModelIOBuffers {
 public:
  explicit ModelBuffersIO(ATensor<float> &input,
                          ATensor<float> &scores) :
      input(input),
      scores(scores) {}

  [[nodiscard]] std::vector<void *> gpu_buffers() const override {
    return {input.gpu_ptr(), scores.gpu_ptr()};
  }
 private:
  ATensor<float> &input;
  ATensor<float> &scores;
};

ScorePredictor::ScorePredictor(std::unique_ptr<IModelInstance> &&model_instance,
                               const Resolution &input_resolution,
                               const int max_batch_size) :
    AAppearanceAnomalyModelRunner(std::move(model_instance)),
    max_batch_size_(max_batch_size) {

  resizer = std::make_unique<frames::opencv::StraightforwardResizer>();
  transformed_frames = std::make_unique<frames::opencv::BatchedFrames>(
      max_batch_size_,
      input_resolution,
      frames::buffer::PixelType::UINT8_RGB
  );
  input_gpu_buffer = std::make_unique<RGBFloat0to1NCHWFramesGPUCompactedBuffer>(max_batch_size_, input_resolution);
  input = std::make_unique<Tensor4D<float>>(max_batch_size_,
                                            input_resolution.height,
                                            input_resolution.width,
                                            3);
  input->bind_gpu(input_gpu_buffer->get_buffer_ptr());

  scores = std::make_unique<Tensor1D<float>>(max_batch_size);
  model_io_buffers = std::make_unique<ModelBuffersIO>(
      *input, *scores
  );

}

void ScorePredictor::sync_input_to_gpu(int batch_size) {
  auto frame_buffer_descriptions = transformed_frames->get_buffer_descriptions();
  input_gpu_buffer->fill_from_gpu_frames(
      std::vector<frames::buffer::Description>(frame_buffer_descriptions.begin(),
                                               frame_buffer_descriptions.begin() + batch_size)
  );

}
void ScorePredictor::sync_output_to_cpu() {
  scores->to_cpu();
}
std::vector<AppearanceAnomalyScore> ScorePredictor::classify(const frames::IBatchedFrames &batched_frames) {
  auto batch_size = static_cast<int>(batched_frames.get_frame_count());
  auto results = std::vector<AppearanceAnomalyScore>();
  results.resize(batch_size);

  resizer->resize(batched_frames, *transformed_frames, frames::Interpolation::BILINEAR);

  sync_input_to_gpu(batch_size);
  model_instance->run(*model_io_buffers, batch_size);
  sync_output_to_cpu();


  for (int i = 0; i < batch_size; i++) {
    results[i] = (*scores)[i];
  }

  return results;
}

}


