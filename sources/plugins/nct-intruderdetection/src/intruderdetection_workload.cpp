#include "nct_intruderdetection/intruderdetection_workload.hpp"
#include <nct_communication/broker.hpp>
#include <nct_detectors/model_runner_factory.hpp>
#include <fmt/format.h>

#include <vector>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "IntruderDetectionWorkload";
constexpr std::string_view OBSERVABILITY_TAG = "IntruderDetection";
}

IntruderdetectionWorkload::IntruderdetectionWorkload(const std::string &name, CUDAParameters &cuda_params,
                                                     const StaticIntruderDetectionSettings &internal_settings)
    : AWorkload(name),
      cuda_params_(cuda_params),
      analytic_settings_{},
      static_settings_{internal_settings},
      detector_variant_{is_sahi_enabled(INTRUDER_DETECTION_SAHI_ENABLED) ? "IntruderDetectionSAHI"
                                                                         : "IntruderDetection"} {}

void IntruderdetectionWorkload::set_analytic_settings(const settings::IntruderDetectionModule &new_settings) {
  analytic_settings_ = new_settings;
}

void IntruderdetectionWorkload::initialize() {
  detector_model_runner_ = DetectorModelRunnerFactory::create(cuda_params_, detector_variant_);
};

std::optional<meta::BatchMeta> IntruderdetectionWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  Log::debug(LOG_TAG, "Processing batch buffer");

  perf::Timings timings;
  perf::ReportProbe probe(timings);

  const auto all_frames = batch_buffer.get_frames();
  auto filtered_frames = all_frames->filter(analytic_settings_.get_enabled_streams());
  probe.report(perf::CHECKPOINT_READING_FRAMES);

  if (filtered_frames->get_frame_count() <= 0) {
    return std::nullopt;
  }

  const auto stored_meta = batch_buffer.read_meta();
  auto detections_meta = stored_meta.create_empty_matching();

  // fill just telemetry settings
  for (const auto &stored_frame_meta : stored_meta) {
    const auto &stream_uuid = stored_frame_meta.first;
    if (analytic_settings_.is_stream_enabled(stream_uuid)) {
      detections_meta[stream_uuid].telemetry.intruder_detection =
          IntruderDetectionTelemetryItem{{}, analytic_settings_.at(stream_uuid)};
    }
  }

  const auto inference_settings = get_settings_for_inference(*filtered_frames);
  probe.report(perf::CHECKPOINT_PREPROCESS);
  auto batched_detections = detector_model_runner_->detect_objects(*filtered_frames, inference_settings);
  probe.report(perf::CHECKPOINT_INFERENCE);
  fill_batch_detections_meta(batched_detections, *filtered_frames, detections_meta);
  probe.report(perf::CHECKPOINT_POSTPROCESS);
  probe.report_total();

  communication::AnalyticStepTime::publish_all(std::string{OBSERVABILITY_TAG}, timings);
  communication::publish_observability_message<communication::AnalyticBatchSize>(std::string{OBSERVABILITY_TAG},
                                                                                 filtered_frames->get_frame_count());

  return std::optional<meta::BatchMeta>(detections_meta);
}

void IntruderdetectionWorkload::fill_batch_detections_meta(const std::vector<DetectedObjects> &batched_detections,
                                                           const frames::IBatchedFrames &frames,
                                                           meta::BatchMeta &batch_meta) const {
  if (batched_detections.size() != frames.get_frame_count()) {
    Log::error(
        LOG_TAG,
        fmt::format("Cannot put detections to metadata - size does not match, got detections sets: {} and frames {}",
                    batched_detections.size(), frames.get_frame_count()));
    throw NoctuaiError("Could not postprocess detections");
  }

  auto batch_size = batched_detections.size();
  for (auto i = 0; i < batch_size; i++) {
    const auto &frame = frames[i];
    fill_frame_detections_meta(batched_detections[i], frame.source_stream_uuid, batch_meta);
  }
}

void IntruderdetectionWorkload::fill_frame_detections_meta(const DetectedObjects &detected_objects,
                                                           const UUID &stream_id, meta::BatchMeta &batch_meta) const {
  meta::FrameMeta &frame_meta = batch_meta[stream_id];
  const auto &settings = frame_meta.telemetry.intruder_detection->settings;

  if (!settings.has_value()) {
    const std::string message{
        fmt::format("Try to fill frame metadata of stream {} but no settings provided", stream_id)};
    Log::error(LOG_TAG, message);
    throw NoctuaiError(message);
  }
  if (0 == settings->inclusion_areas.polygons.size()) {
    const std::string message{
        fmt::format("Try to fill frame metadata of stream {} but settings have empty inclusion areas", stream_id)};
    Log::error(LOG_TAG, message);
    throw NoctuaiError(message);
  }

  const auto &inclusion_areas = settings->inclusion_areas;
  IntruderDetectionTelemetry result{};

  auto telemetry_fill = [&result, &inclusion_areas](const DetectedObject &detection) {
    // we take under consideration a center point of bottom edge of detection bounding box
    if (inclusion_areas.point_in_polygons(detection.relative_box.get_bottom_center())) {
      result.intruder_detections.emplace_back(detection.confidence, detection.relative_box);
    } else {
      result.other_detections.emplace_back(detection.confidence, detection.relative_box);
    }
  };

  std::for_each(detected_objects.begin(), detected_objects.end(), telemetry_fill);
  frame_meta.telemetry.intruder_detection->value = result;
}

std::vector<DetectorSettingsValues> IntruderdetectionWorkload::get_settings_for_inference(
    const frames::IBatchedFrames &frames) const {
  const auto batch_size = frames.get_frame_count();
  std::vector<DetectorSettingsValues> settings_values;
  settings_values.reserve(batch_size);

  for (int i = 0; i < batch_size; i++) {
    const auto &frame = frames[i];
    const auto stream_settings = analytic_settings_.at(frame.source_stream_uuid);

    settings_values.emplace_back(stream_settings.detection_threshold, static_settings_.iou_threshold,
                                 static_settings_.use_history, static_settings_.max_detections,
                                 static_settings_.classes_to_detect);
  }

  return settings_values;
}

}
