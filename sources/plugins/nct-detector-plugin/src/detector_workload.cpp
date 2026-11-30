#include "nct_detector_plugin/detector_workload.hpp"

#include <nct_detectors/model_runner_factory.hpp>
#include <nct_communication/broker.hpp>
#include <nct_core/utils/map.hpp>
#include <nct_core/utils/env.hpp>

#include <fmt/format.h>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "DetectorWorkload";
constexpr std::string_view PERF_TAG = "detectorWorkload";
constexpr std::string_view OBSERVABILITY_TAG = "Detector";
}

ObjectID next_id = 0;

std::optional<meta::BatchMeta> DetectorWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  perf::Timings timings;
  perf::ReportProbe probe(timings);

  auto all_frames = batch_buffer.get_frames();
  auto frames = all_frames->filter(analytic_settings_.get_enabled_streams());
  probe.report(perf::CHECKPOINT_READING_FRAMES);

  auto stored_meta = batch_buffer.read_meta();
  auto detections_meta = stored_meta.create_empty_matching();

  for (const auto &stored_frame_meta : stored_meta) {
    const auto &stream_id = stored_frame_meta.first;
    if (analytic_settings_.is_stream_enabled(stream_id)) {
      detections_meta[stream_id].telemetry.detector = DetectorTelemetryItem{{}, analytic_settings_.at(stream_id)};
    }
  }

  auto inference_settings = get_settings_for_inference(*frames);
  probe.report(perf::CHECKPOINT_PREPROCESS);
  auto batched_detections = detector_model_runner_->detect_objects(*frames, inference_settings);
  probe.report(perf::CHECKPOINT_INFERENCE);
  fill_batch_detections_meta(batched_detections, *frames, detections_meta);
  probe.report(perf::CHECKPOINT_POSTPROCESS);
  probe.report_total();

  communication::AnalyticStepTime::publish_all(std::string{OBSERVABILITY_TAG}, timings);
  communication::publish_observability_message<communication::AnalyticBatchSize>(std::string{OBSERVABILITY_TAG},
                                                                                 frames->get_frame_count());
  communication::publish_observability_message<communication::AnalyticNumObjectsOfInterests>(
      std::string{PERF_TAG}, analytic_settings_.get_num_of_enabled_streams());

  performance_report_ = perf::Report(batch_buffer.get_batch_size(), PERF_TAG, std::move(timings));
  (*performance_report_) += detector_model_runner_->get_last_performance_report();

  return std::optional<meta::BatchMeta>(detections_meta);
}

void DetectorWorkload::fill_batch_detections_meta(const std::vector<DetectedObjects> &batched_detections,
                                                  const frames::IBatchedFrames &frames, meta::BatchMeta &batch_meta) {
  if (batched_detections.size() != frames.get_frame_count()) {
    Log::error(LOG_TAG, fmt::format("Cannot put detections to metadata - size does not match, got: {} and {}",
                                    batched_detections.size(), frames.get_frame_count()));
    throw NoctuaiError("Could not process detector");
  }

  auto batch_size = batched_detections.size();
  for (auto i = 0; i < batch_size; i++) {
    const auto &frame = frames[i];
    fill_frame_detections_meta(batched_detections[i], frame.source_stream_uuid, batch_meta[frame.source_stream_uuid]);
  }
}

void DetectorWorkload::fill_frame_detections_meta(const DetectedObjects &detected_objects, const UUID &stream_id,
                                                  meta::FrameMeta &frame_meta) {
  auto &telemetry_objects = frame_meta.telemetry.detector->value.objects;

  std::transform(detected_objects.begin(), detected_objects.end(), std::back_inserter(telemetry_objects),
                 [this](const DetectedObject &detected_object) {
                   if (!use_tracker_) {
                     return DetectedObject{next_id++, detected_object.label, detected_object.confidence,
                                           detected_object.absolute_box, detected_object.relative_box};
                   }

                   return detected_object;
                 });
}

void DetectorWorkload::initialize() {
  auto detector_variant = EnvProvider::get("VPA_DETECTOR_MODEL_VARIANT", "BedExit");
  detector_model_runner_ = DetectorModelRunnerFactory::create(cuda_params_, detector_variant);
}

void DetectorWorkload::set_analytic_settings(const settings::DetectorModule &new_settings) {
  Log::debug(LOG_TAG, "Set analytic settings");
  analytic_settings_ = new_settings;
}

std::vector<DetectorSettingsValues> DetectorWorkload::get_settings_for_inference(
    const frames::IBatchedFrames &frames) const {
  const auto batch_size = frames.get_frame_count();
  std::vector<DetectorSettingsValues> settings_values;
  settings_values.reserve(batch_size);

  for (int i = 0; i < batch_size; i++) {
    const auto &frame = frames[i];
    const auto stream_settings = analytic_settings_.at(frame.source_stream_uuid);

    settings_values.emplace_back(stream_settings.detection_threshold, static_settings_.iou_threshold,
                                 static_settings_.use_history, static_settings_.max_detections,
                                 stream_settings.detected_classes);
  }

  return settings_values;
}
}
