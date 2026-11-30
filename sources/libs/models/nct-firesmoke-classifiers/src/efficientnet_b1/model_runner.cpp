#include <nct_core/ml/tasks/firesmoke.hpp>

#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/resizer.hpp>

#include "model_runner.hpp"
#include <nct_core/ml/tensor_creator.hpp>
#include <fmt/format.h>

namespace nct::ml::firesmoke::efficientnetB1 {

constexpr std::string_view PERF_TAG = "2ndStepFireSmoke";

EfficientNetB1ModelRunner::EfficientNetB1ModelRunner(std::unique_ptr<IModelInstance>&& model_instance,
                                                     const Resolution& input_resolution, const int max_batch_size)
    : AFiresmokeClassifier(std::move(model_instance)),
      input(TensorCreator<float>::create_4d(model_instance_->model_settings.input_tensor_name,
                                            model_instance_->model_settings)),
      fire_scores(TensorCreator<float>::create_1d("output_1", model_instance_->model_settings)),
      smoke_scores(TensorCreator<float>::create_1d("output_2", model_instance_->model_settings)),
      max_batch_size_(max_batch_size) {
  resizer = std::make_unique<frames::opencv::StraightforwardResizer>();
  transformed_frames = std::make_unique<frames::opencv::BatchedFrames>(max_batch_size_, input_resolution,
                                                                       frames::buffer::PixelType::UINT8_RGB);
  input_gpu_buffer = std::make_unique<RGBFloat0to255NHWCFramesGPUCompactedBuffer>(max_batch_size_, input_resolution);
  input.bind_gpu(input_gpu_buffer->get_buffer_ptr());

  model_io_buffers_ = std::make_unique<DefaultModelIOBuffers>(TensorRefVector{input, smoke_scores, fire_scores});
}

void EfficientNetB1ModelRunner::classify(const frames::IBatchedFrames& batched_frames,
                                         std::vector<ml::FiresmokeScore>& result_scores_out) {
  auto batch_size = batched_frames.get_frame_count();
  auto timings = perf::Timings();
  auto probe = perf::ReportProbe(timings);

  resizer->resize(batched_frames, *transformed_frames, frames::Interpolation::BILINEAR);
  probe.report(perf::CHECKPOINT_PREPROCESS);

  sync_input_to_gpu(batch_size);
  probe.report(perf::CHECKPOINT_TO_GPU);

  model_instance_->run(*model_io_buffers_, batch_size);
  probe.report(perf::CHECKPOINT_INFERENCE);

  sync_output_to_cpu();
  parse_scores_from_tensors(batch_size, result_scores_out);
  probe.report(perf::CHECKPOINT_TO_CPU);

  probe.report_total();
  performance_report_ = perf::Report(batch_size, PERF_TAG, std::move(timings));
}

void EfficientNetB1ModelRunner::parse_scores_from_tensors(int batch_size,
                                                          std::vector<ml::FiresmokeScore>& result_scores_out) {
  for (int i = 0; i < batch_size; i++) {
    auto fire_score = fire_scores[i];
    auto smoke_score = smoke_scores[i];

    result_scores_out[i] = FiresmokeScore{fire_score, smoke_score};
  }
}

void EfficientNetB1ModelRunner::sync_input_to_gpu(int batch_size) {
  auto frame_buffer_descriptions = transformed_frames->get_buffer_descriptions();
  input_gpu_buffer->fill_from_gpu_frames(std::vector<frames::buffer::Description>(
      frame_buffer_descriptions.begin(), frame_buffer_descriptions.begin() + batch_size));
}

void EfficientNetB1ModelRunner::sync_output_to_cpu() {
  fire_scores.to_cpu();
  smoke_scores.to_cpu();
}

std::optional<perf::Report> EfficientNetB1ModelRunner::get_last_performance_report() const {
  return performance_report_;
}

EfficientnetPytorchModelRunner::EfficientnetPytorchModelRunner(std::unique_ptr<IModelInstance>&& model_instance)
    : AFiresmokeClassifier(std::move(model_instance)),
      input(TensorCreator<float>::create_4d(model_instance_->model_settings.input_tensor_name,
                                            model_instance_->model_settings)),
      output(TensorCreator<float>::create_2d("output", model_instance_->model_settings)),
      max_batch_size_(model_instance_->model_settings.get_max_batch_size()) {
  resizer = std::make_unique<frames::opencv::StraightforwardResizer>();
  transformed_frames = std::make_unique<frames::opencv::BatchedFrames>(
      max_batch_size_, model_instance_->model_settings.resolution, frames::buffer::PixelType::UINT8_RGB);
  input_gpu_buffer = std::make_unique<RGBFloat0to1NCHWFramesGPUCompactedBuffer>(
      max_batch_size_, model_instance_->model_settings.resolution);
  input.bind_gpu(input_gpu_buffer->get_buffer_ptr());

  model_io_buffers_ = std::make_unique<DefaultModelIOBuffers>(TensorRefVector{input, output});
}

void EfficientnetPytorchModelRunner::classify(const frames::IBatchedFrames& batched_frames,
                                              std::vector<ml::FiresmokeScore>& result_scores_out) {
  auto batch_size = batched_frames.get_frame_count();
  resizer->resize(batched_frames, *transformed_frames, frames::Interpolation::AREA);

  sync_input_to_gpu(batch_size);
  model_instance_->run(*model_io_buffers_, batch_size);
  sync_output_to_cpu();
  parse_scores_from_tensors(batch_size, result_scores_out);
}

void EfficientnetPytorchModelRunner::parse_scores_from_tensors(int batch_size,
                                                               std::vector<ml::FiresmokeScore>& result_scores_out) {
  for (int i = 0; i < batch_size; i++) {
    auto fire_score = output[i][0];
    auto smoke_score = output[i][1];

    result_scores_out[i] = FiresmokeScore{fire_score, smoke_score};
  }
}

void EfficientnetPytorchModelRunner::sync_input_to_gpu(int batch_size) {
  auto frame_buffer_descriptions = transformed_frames->get_buffer_descriptions();
  input_gpu_buffer->fill_from_gpu_frames(std::vector<frames::buffer::Description>(
      frame_buffer_descriptions.begin(), frame_buffer_descriptions.begin() + batch_size));
}

void EfficientnetPytorchModelRunner::sync_output_to_cpu() { output.to_cpu(); }
}