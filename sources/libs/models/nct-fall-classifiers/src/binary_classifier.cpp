#include "binary_classifier.hpp"
#include <nct_core/log.hpp>

#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/resizer.hpp>
#include <fmt/format.h>

namespace nct::ml::fall {

constexpr std::string_view LOG_TAG = "FallModel";
constexpr std::string_view PERF_TAG = "fallBinaryClassifier";

class InferenceHelper : public IInferenceHelper<FallScore, boost::none_t> {
 public:
  explicit InferenceHelper(int max_batch_size, const Resolution &input_resolution, AFramesGPUBuffer &input_gpu_buffer,
                           Tensor1D<float> &scores)
      : transformed_frames_(max_batch_size, input_resolution, frames::buffer::PixelType::UINT8_RGB),
        input_gpu_buffer_(input_gpu_buffer),
        transformed_frames_buffers_(transformed_frames_.get_buffer_descriptions()),
        scores_(scores) {}

  void pre_inference(const frames::IBatchedFrames &input_frames_chunk) override {
    auto batch_size = input_frames_chunk.get_frame_count();
    Log::debug(LOG_TAG, fmt::format("Pre inference functor, running with chunk of size: {}", batch_size));

    static_cast<frames::IResizer &>(resizer_).resize(input_frames_chunk, transformed_frames_,
                                                     frames::Interpolation::AREA);
    input_gpu_buffer_.fill_from_gpu_frames(std::vector<frames::buffer::Description>(
        transformed_frames_buffers_.begin(), transformed_frames_buffers_.begin() + batch_size));
  }

  std::vector<FallScore> post_inference(const ChunkedIndices &indices,
                                        const std::vector<boost::none_t> &settings) override {
    const auto &batch_size = indices.get_batch_size();
    auto result = std::vector<FallScore>(batch_size);
    Log::debug(LOG_TAG, fmt::format("Post inference functor, running on chunk from: {} to {}, size: {}", indices.begin,
                                    indices.end, batch_size));

    scores_.to_cpu();

    for (auto i = 0; i < batch_size; i++) {
      result[i] = scores_[i];
    }

    return result;
  }

 private:
  frames::opencv::BatchedFrames transformed_frames_;
  frames::opencv::StraightforwardResizer resizer_;
  AFramesGPUBuffer &input_gpu_buffer_;

  std::vector<frames::buffer::Description> transformed_frames_buffers_;
  Tensor1D<float> &scores_;
};

BinaryClassifier::BinaryClassifier(std::unique_ptr<IModelInstance> &&model_instance, const Resolution &input_resolution,
                                   const int max_batch_size)
    : AFallClassifier(std::move(model_instance)),
      max_batch_size_(max_batch_size),
      input(max_batch_size_, input_resolution.height, input_resolution.width, 3),
      scores(max_batch_size_) {
  Log::info(LOG_TAG, fmt::format("Max batch size: {}", max_batch_size_));

  input_gpu_buffer = std::make_unique<RGBFloat0to255NHWCFramesGPUCompactedBuffer>(max_batch_size, input_resolution);
  input.bind_gpu(input_gpu_buffer->get_buffer_ptr());

  model_io_buffers_ = std::make_unique<DefaultModelIOBuffers>(TensorRefVector({input, scores}));

  auto input_res = Resolution(input.shape()[1], input.shape()[2]);
  chunked_batch_runner_ = std::make_unique<ChunkedBatchRunner_t>(
      std::make_shared<InferenceHelper>(max_batch_size_, input_res, *input_gpu_buffer, scores));
}

std::vector<FallScore> BinaryClassifier::classify(const frames::IBatchedFrames &batched_frames) {
  auto timings = perf::Timings();
  auto probe = perf::ReportProbe(timings);
  auto batch_size = batched_frames.get_frame_count();

  auto results = chunked_batch_runner_->run(*model_instance_, *model_io_buffers_, batched_frames, {});

  probe.report_total();
  performance_report_ = perf::Report(batch_size, PERF_TAG, std::move(timings));
  return results;
}

void BinaryClassifier::sync_input_to_gpu(int batch_size) {
  auto frame_buffer_descriptions = transformed_frames->get_buffer_descriptions();
  input_gpu_buffer->fill_from_gpu_frames(std::vector<frames::buffer::Description>(
      frame_buffer_descriptions.begin(), frame_buffer_descriptions.begin() + batch_size));
}

void BinaryClassifier::sync_output_to_cpu() { scores.to_cpu(); }

}
