#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/resizer.hpp>
#include "model_runner.hpp"
#include <fmt/format.h>

namespace nct::ml::ppe {

constexpr std::string_view LOG_TAG = "PPEModel";

float sigmoid(const float &x) { return 1 / (1 + exp(-x)); }

class InferenceHelper : public IInferenceHelper<PPEScore, boost::none_t> {
 public:
  explicit InferenceHelper(int max_batch_size, const Resolution &input_resolution, AFramesGPUBuffer &input_gpu_buffer,
                           Tensor2D<float> &scores)
      : transformed_frames_(max_batch_size, input_resolution, frames::buffer::PixelType::UINT8_RGB),
        input_gpu_buffer_(input_gpu_buffer),
        transformed_frames_buffers_(transformed_frames_.get_buffer_descriptions()),
        output_(scores) {}

  void pre_inference(const frames::IBatchedFrames &input_frames_chunk) override {
    auto batch_size = input_frames_chunk.get_frame_count();
    Log::debug(LOG_TAG, fmt::format("Pre inference functor, running with chunk of size: {}", batch_size));

    static_cast<frames::IResizer &>(resizer_).resize(input_frames_chunk, transformed_frames_,
                                                     frames::Interpolation::AREA);
    input_gpu_buffer_.fill_from_gpu_frames(std::vector<frames::buffer::Description>(
        transformed_frames_buffers_.begin(), transformed_frames_buffers_.begin() + batch_size));
  }

  std::vector<PPEScore> post_inference(const ChunkedIndices &indices,
                                       const std::vector<boost::none_t> &settings) override {
    const auto &batch_size = indices.get_batch_size();
    auto results = std::vector<PPEScore>(batch_size);
    Log::debug(LOG_TAG, fmt::format("Post inference functor, running on chunk from: {} to {}, size: {}", indices.begin,
                                    indices.end, batch_size));

    output_.to_cpu();

    for (auto i = 0; i < batch_size; i++) {
      float hat_equipped_probability = sigmoid((output_)[i][0]);
      float vest_equipped_probability = sigmoid((output_)[i][1]);

      results[i] = PPEScore{hat_equipped_probability, vest_equipped_probability};
    }

    return results;
  }

 private:
  frames::opencv::BatchedFrames transformed_frames_;
  frames::opencv::StraightforwardResizer resizer_;
  AFramesGPUBuffer &input_gpu_buffer_;

  std::vector<frames::buffer::Description> transformed_frames_buffers_;
  Tensor2D<float> &output_;
};

HatVestPPEModelRunner::HatVestPPEModelRunner(std::unique_ptr<IModelInstance> &&model_instance)
    : APPEClassifier(std::move(model_instance)),
      max_batch_size_(model_instance_->model_settings.get_max_batch_size()),
      input_resolution_(model_instance_->model_settings.resolution),
      input_(max_batch_size_, 3, input_resolution_.height, input_resolution_.width),
      output_(max_batch_size_, 2) {
  input_gpu_buffer_ = std::make_unique<RGBFloat0to1NCHWFramesGPUCompactedBuffer>(max_batch_size_, input_resolution_);
  input_.bind_gpu(input_gpu_buffer_->get_buffer_ptr());

  model_io_buffers_ = std::make_unique<DefaultModelIOBuffers>(TensorRefVector({input_, output_}));
  chunked_batch_runner_ = std::make_unique<ChunkedBatchRunner_t>(
      std::make_shared<InferenceHelper>(max_batch_size_, input_resolution_, *input_gpu_buffer_, output_));
}

std::vector<PPEScore> HatVestPPEModelRunner::classify(frames::IBatchedFrames &batched_frames) {
  Log::debug(LOG_TAG, fmt::format("Running PPE classifier on total batch: {}", batched_frames.get_frame_count()));

  auto results = chunked_batch_runner_->run(*model_instance_, *model_io_buffers_, batched_frames, {});

  return results;
}

}
