#include <nct_detectors/yolo/yolo_based_model_runner.hpp>
#include <nct_core/ml/tensor_creator.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <fmt/format.h>

namespace nct::ml::detector {

namespace {
constexpr std::string_view LOG_TAG = "YOLO";
}

DetectedObjects apply_box_transformation(const DetectedObjects &detected_objects,
                                         frames::AGeometryTransformer &geometry_transformer) {
  DetectedObjects transformed_detections;

  std::transform(detected_objects.begin(), detected_objects.end(), std::back_inserter(transformed_detections),
                 [&geometry_transformer](const DetectedObject &detection) {
                   const auto absolute_box = geometry_transformer.to_original(detection.absolute_box);
                   const auto relative_box = absolute_box / geometry_transformer.original_resolution;
                   return DetectedObject{detection.label, detection.confidence, absolute_box, relative_box};
                 });

  return transformed_detections;
}

YoloBasedModelRunner::YoloBasedModelRunner(std::unique_ptr<IModelInstance> &&model_instance,
                                           std::unique_ptr<LabelMapper> &&label_mapper,
                                           const nct::ml::detector::IOTensorNames &tensor_names,
                                           std::unique_ptr<frames::IResizer> resizer,
                                           std::unique_ptr<RGBFramesBuffer> input_gpu_buffer,
                                           const bool scale_boxes_to_detector_resolution)
    :

      ADetectorModelRunner(std::move(model_instance)),
      input_(TensorCreator<float>::create_4d(tensor_names.input, model_instance_->model_settings)),
      boxes_(TensorCreator<float>::create_3d(tensor_names.boxes, model_instance_->model_settings)),
      classes_(TensorCreator<int>::create_2d(tensor_names.classes, model_instance_->model_settings)),
      scores_(TensorCreator<float>::create_2d(tensor_names.scores, model_instance_->model_settings)),
      input_resolution_(model_instance_->model_settings.resolution),
      max_batch_size_(model_instance_->model_settings.get_max_batch_size()) {
  transformed_frames_ = std::make_shared<frames::opencv::BatchedFrames>(max_batch_size_, input_resolution_,
                                                                        frames::buffer::PixelType::UINT8_RGB);
  input_gpu_buffer_ = std::move(input_gpu_buffer);
  input_.bind_gpu(input_gpu_buffer_->get_buffer_ptr());

  resizer_ = std::move(resizer);

  postprocessor_ = std::make_unique<SeparateTensorsDetectorPostprocessor>(std::move(label_mapper), input_resolution_,
                                                                          scale_boxes_to_detector_resolution);

  model_io_buffers_ = std::make_unique<DefaultModelIOBuffers>(TensorRefVector{input_, scores_, classes_, boxes_});

  perf_tag_ = model_instance_->model_settings.name;
}

void YoloBasedModelRunner::sync_input_to_gpu(int batch_size) {
  using nct::frames::buffer::Description;
  const auto frame_buffer_descriptions = transformed_frames_->get_buffer_descriptions();

  input_gpu_buffer_->fill_from_gpu_frames(
      std::vector<Description>(frame_buffer_descriptions.begin(), frame_buffer_descriptions.begin() + batch_size));
}

void YoloBasedModelRunner::sync_output_to_cpu() {
  boxes_.to_cpu();
  classes_.to_cpu();
  scores_.to_cpu();
}

std::vector<DetectedObjects> YoloBasedModelRunner::detect_objects(frames::IBatchedFrames &batched_frames,
                                                                  const std::vector<DetectorSettingsValues> &settings) {
  auto timings = perf::Timings();
  auto probe = perf::ReportProbe(timings);
  auto batch_size = static_cast<int>(batched_frames.get_frame_count());

  // input for inference is created by combination of: resize() + sync_input_to_gpu()
  auto coord_transformations = resizer_->resize(batched_frames, *transformed_frames_, frames::Interpolation::AREA);
  probe.report(perf::CHECKPOINT_PREPROCESS);
  sync_input_to_gpu(batch_size);
  probe.report(perf::CHECKPOINT_TO_GPU);

  Log::debug(LOG_TAG, fmt::format("Running model on batch size: {}", batch_size));
  model_instance_->run(*model_io_buffers_, batch_size);
  probe.report(perf::CHECKPOINT_INFERENCE);

  sync_output_to_cpu();
  probe.report(perf::CHECKPOINT_TO_CPU);

  auto detections = postprocessor_->run(DetectorSeparateTensors{boxes_, classes_, scores_}, batched_frames, settings);
  auto transformed_detections = std::vector<DetectedObjects>();

  std::transform(detections.begin(), detections.end(), coord_transformations.begin(),
                 std::back_inserter(transformed_detections),
                 [](DetectedObjects &detections, frames::GeometryTransformerPtr &coord_transformation) {
                   return apply_box_transformation(detections, *coord_transformation);
                 });

  probe.report(perf::CHECKPOINT_POSTPROCESS);
  probe.report_total();

  performance_report_ = std::optional<perf::Report>(perf::Report(batch_size, perf_tag_, std::move(timings)));
  return transformed_detections;
}

}
