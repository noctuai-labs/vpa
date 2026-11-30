#include "nct_firesmoke_classifers/efficientnet_b1/cams_model_runner.hpp"
#include <nct_opencv/frames/transformers/resizer.hpp>
#include <nct_opencv/frames/frames.hpp>

#include <nct_core/ml/tensor_creator.hpp>

namespace nct::ml::firesmoke {

constexpr std::string_view PERF_TAG = "1stStepFireSmoke";

CAMSModelRunner::CAMSModelRunner(
    std::unique_ptr<IModelInstance> &&model_instance
) : AFireSmokeCAMSClassifier(std::move(model_instance)),
    input(TensorCreator<float>::create_4d(model_instance_->model_settings.input_tensor_name,
                                          model_instance_->model_settings)),
    fire_scores(TensorCreator<float>::create_1d("output_1", model_instance_->model_settings)),
    smoke_scores(TensorCreator<float>::create_1d("output_2", model_instance_->model_settings)),
    fire_cams(TensorCreator<float>::create_3d("output_3", model_instance_->model_settings)),
    smoke_cams(TensorCreator<float>::create_3d("output_4", model_instance_->model_settings)),
    input_resolution_(model_instance_->model_settings.resolution),
    max_batch_size_(model_instance_->model_settings.get_max_batch_size()) {

  resizer = std::make_unique<frames::opencv::StraightforwardResizer>();
  transformed_frames = std::make_unique<frames::opencv::BatchedFrames>(
      max_batch_size_,
      input_resolution_,
      frames::buffer::PixelType::UINT8_RGB
  );
  input_gpu_buffer = std::make_unique<RGBFloat0to255NHWCFramesGPUCompactedBuffer>(
      max_batch_size_, input_resolution_
  );
  input.bind_gpu(input_gpu_buffer->get_buffer_ptr());

  cam_size_ = Resolution(
      CAMSModelRunner::infer_cam_size(input_resolution_.width),
      CAMSModelRunner::infer_cam_size(input_resolution_.height)
  );

  // WARNING: order of these tensors matters! It IS NOT the order
  // returned by .onnx file, but reordered by TensorRT!
  // Preview your outputs in Netron or TensorRT logs to make sure
  // you have the correct ordering - otherwise you will get
  // garbage results.
  model_io_buffers_ = std::make_unique<DefaultModelIOBuffers>(
      TensorRefVector{input, smoke_cams, smoke_scores, fire_cams, fire_scores}
  );
}

int CAMSModelRunner::infer_cam_size(int input_dimension) {
  return static_cast<int>(
      std::ceil(static_cast<float>(input_dimension) / 32.0)
  );
}

std::vector<FiresmokeScore> CAMSModelRunner::classify(frames::IBatchedFrames &batched_frames) {
  auto batch_size = static_cast<int>(batched_frames.get_frame_count());
  auto timings = perf::Timings();
  auto probe = perf::ReportProbe(timings);

  resizer->resize(batched_frames, *transformed_frames, frames::Interpolation::BILINEAR);
  probe.report(perf::CHECKPOINT_PREPROCESS);

  sync_input_to_gpu(batch_size);
  probe.report(perf::CHECKPOINT_TO_GPU);

  model_instance_->run(*model_io_buffers_, batch_size);
  probe.report(perf::CHECKPOINT_INFERENCE);

  sync_output_to_cpu();

  auto batched_output = parse_output_from_tensors(batch_size);

  auto results = std::vector<FiresmokeScore>(batch_size);
  results.reserve(batch_size);

  for (int i = 0; i < batch_size; i++) {
    auto size = batched_frames.get_buffer_descriptions()[i].resolution;
    auto output = batched_output[i];

    auto fire_suspect_box = cams::CamBoxCutter::get_fire_suspect_box(size, output.fire_cam, output.smoke_cam);
    results[i] = FiresmokeScore{
        output.fire_score,
        output.smoke_score,
        fire_suspect_box
    };
  }

  probe.report(perf::CHECKPOINT_TO_CPU);
  probe.report_total();
  performance_report_ = perf::Report(batch_size, PERF_TAG, std::move(timings));

  return results;

}

void CAMSModelRunner::sync_input_to_gpu(int batch_size) {
  auto frame_buffer_descriptions = transformed_frames->get_buffer_descriptions();
  input_gpu_buffer->fill_from_gpu_frames(
      std::vector<frames::buffer::Description>(
          frame_buffer_descriptions.begin(),
          frame_buffer_descriptions.begin() + batch_size
      )
  );
}

void CAMSModelRunner::sync_output_to_cpu() {
  fire_scores.to_cpu();
  smoke_scores.to_cpu();
  fire_cams.to_cpu();
  smoke_cams.to_cpu();
}

std::vector<FireSmokeCAMSModelOutput> CAMSModelRunner::parse_output_from_tensors(int batch_size) {
  auto results_batch = std::vector<FireSmokeCAMSModelOutput>(batch_size);

  for (int i = 0; i < batch_size; i++) {
    auto fire_score = fire_scores[i];
    auto smoke_score = smoke_scores[i];

    auto fire_cam = cv::Mat(cam_size_.width, cam_size_.height, CV_32FC1, fire_cams[i].cpu_ptr());
    auto smoke_cam = cv::Mat(cam_size_.width, cam_size_.height, CV_32FC1, smoke_cams[i].cpu_ptr());

    results_batch[i] = FireSmokeCAMSModelOutput{
        fire_score,
        smoke_score,
        fire_cam,
        smoke_cam
    };
  }

  return results_batch;
}

std::optional<perf::Report> CAMSModelRunner::get_last_performance_report() const {
  return performance_report_;
}

CamsV2ModelRunner::CamsV2ModelRunner(std::unique_ptr<IModelInstance> &&model_instance) :
    AFireSmokeCAMSClassifier(std::move(model_instance)),
    input_resolution_(model_instance_->model_settings.resolution),
    max_batch_size_(model_instance_->model_settings.get_max_batch_size()),
    input_(TensorCreator<float>::create_4d("input", model_instance_->model_settings)),
    scores_(TensorCreator<float>::create_2d("output", model_instance_->model_settings)),
    cams_(TensorCreator<float>::create_4d("onnx::ReduceSum_939", model_instance_->model_settings)) {

  resizer = std::make_unique<frames::opencv::StraightforwardResizer>();
  transformed_frames = std::make_unique<frames::opencv::BatchedFrames>(
      max_batch_size_,
      input_resolution_,
      frames::buffer::PixelType::UINT8_RGB
  );
  input_gpu_buffer = std::make_unique<RGBFloat0to1NCHWFramesGPUCompactedBuffer>(
      max_batch_size_, input_resolution_
  );
  input_.bind_gpu(input_gpu_buffer->get_buffer_ptr());


  model_io_buffers_ = std::make_unique<DefaultModelIOBuffers>(
      TensorRefVector{input_, cams_, scores_}
  );
}

std::vector<FiresmokeScore> CamsV2ModelRunner::classify(frames::IBatchedFrames &batched_frames) {
  auto batch_size = static_cast<int>(batched_frames.get_frame_count());

  resizer->resize(batched_frames, *transformed_frames, frames::Interpolation::BILINEAR);

  sync_input_to_gpu(batch_size);
  model_instance_->run(*model_io_buffers_, batch_size);
  sync_output_to_cpu();

  auto results = std::vector<FiresmokeScore>(batch_size);

  for (int i = 0; i < batch_size; i++) {
    results[i] = FiresmokeScore{
        scores_[i][0],
        scores_[i][1]
    };
  }

  return results;
}

void CamsV2ModelRunner::sync_input_to_gpu(int batch_size) {
  auto frame_buffer_descriptions = transformed_frames->get_buffer_descriptions();
  input_gpu_buffer->fill_from_gpu_frames(
      std::vector<frames::buffer::Description>(
          frame_buffer_descriptions.begin(),
          frame_buffer_descriptions.begin() + batch_size
      )
  );
}

void CamsV2ModelRunner::sync_output_to_cpu() {
  scores_.to_cpu();
}

}
