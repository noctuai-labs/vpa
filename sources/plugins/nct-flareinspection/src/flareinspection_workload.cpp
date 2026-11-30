#include "nct_flareinspection/flareinspection_workload.hpp"
#include <nct_core/ml/tasks/flareinspection.hpp>
#include <nct_communication/broker.hpp>
#include <nct_detectors/model_runner_factory.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/extractor.hpp>

#include <algorithm>
#include <vector>

#include <fmt/format.h>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "FlareinspectionWorkload";
constexpr std::string_view OBSERVABILITY_TAG = "Flareinspection";
constexpr size_t max_monitoring_zones{40};
}

FlareinspectionWorkload::FlareinspectionWorkload(const std::string &name, CUDAParameters &cuda_params,
                                                 const StaticFlareinspectionSettings &internal_settings)
    : AWorkload(name),
      cuda_params_(cuda_params),
      analytic_settings_{},
      static_settings_(internal_settings),
      detector_variant_{"FlareInspection"},
      inference_area_calc_{} {}

void FlareinspectionWorkload::set_analytic_settings(const settings::FlareInspectionModule &new_settings) {
  analytic_settings_ = new_settings;
}

void FlareinspectionWorkload::initialize() {
  detector_model_runner_ = DetectorModelRunnerFactory::create(cuda_params_, detector_variant_);
  inference_area_calc_.set_inference_area_resolution(detector_model_runner_->get_model_resolution());
  extractor_ = std::make_unique<frames::opencv::Extractor>();
};

std::optional<meta::BatchMeta> FlareinspectionWorkload::process_buffer(IBatchBuffer &batch_buffer) {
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

  for (const auto &stored_frame_meta : stored_meta) {
    const auto &stream_uuid = stored_frame_meta.first;
    if (analytic_settings_.is_stream_enabled(stream_uuid)) {
      detections_meta[stream_uuid].telemetry.flareinspection =
          FlareInspectionTelemetryItem{{}, analytic_settings_.at(stream_uuid)};
    }
  }

  std::vector<ROI_data> rois_data;
  frames::opencv::BatchedFrames inference_frames;

  for (size_t index = 0; index < filtered_frames->get_frame_count(); index++) {
    const auto &frame = (*filtered_frames)[index];
    const auto &settings = analytic_settings_.at(frame.source_stream_uuid);
    const auto &rois = settings.monitoring_zones;

    if (rois.empty()) {
      Log::error(LOG_TAG,
                 fmt::format("Invalid Flareinspection settings for stream {}. There is not any monitoring zone",
                             frame.source_stream_uuid));
      throw NoctuaiError("Invalid Flareinspection settings.");
    }

    if (rois.find(FlareInspectionSettings::default_frame_id) != rois.end()) {
      if (rois.size() != 1) {
        Log::error(LOG_TAG, fmt::format("Invalid Flareinspection settings for stream {}. Get default ROI with ID "
                                        "\"{}\" but also other ROIs defined",
                                        frame.source_stream_uuid, FlareInspectionSettings::default_frame_id));
        throw NoctuaiError("Invalid Flareinspection settings.");
      }
      inference_frames.add_frame(frame);
      rois_data.push_back(get_entire_frame_roi_data(frame));
    } else {
      frames::BoxesToExtract rois_to_extract;
      for (const auto &[id, relative_roi] : rois) {
        const auto absolute_roi = relative_roi * frame.get_resolution();
        const auto absolute_inference_bbox = inference_area_calc_.get(relative_roi, frame.get_resolution());

        rois_to_extract.push_back(absolute_inference_bbox);
        rois_data.emplace_back(id, absolute_roi, absolute_inference_bbox, frame.get_resolution());
      }
      const auto insets = extractor_->extract_regions(frame, rois_to_extract);
      for (size_t inset_idx = 0; inset_idx < insets->get_frame_count(); ++inset_idx) {
        inference_frames.add_frame((*insets)[inset_idx]);
      }
    }

    if (const auto number_of_rois = inference_frames.get_frame_count(); number_of_rois > max_monitoring_zones) {
      Log::error(LOG_TAG,
                 fmt::format("Flareinspection - too many monitoring zones defined. Defined: {}, max. handled zones: {}",
                             number_of_rois, max_monitoring_zones));
      throw NoctuaiError("Flareinspection - too many monitoring zones defined.");
    }
  }

  // TODO: here we have a bug: get_settings_for_inference() return always static settings without updating threshold
  // values for inference
  const auto inference_settings = get_settings_for_inference(inference_frames);
  probe.report(perf::CHECKPOINT_PREPROCESS);
  const auto batched_detections = detector_model_runner_->detect_objects(inference_frames, inference_settings);
  probe.report(perf::CHECKPOINT_INFERENCE);

  fill_batch_meta(batched_detections, inference_frames, detections_meta, rois_data);
  probe.report(perf::CHECKPOINT_POSTPROCESS);
  probe.report_total();

  communication::AnalyticStepTime::publish_all(std::string{OBSERVABILITY_TAG}, timings);
  communication::publish_observability_message<communication::AnalyticBatchSize>(std::string{OBSERVABILITY_TAG},
                                                                                 filtered_frames->get_frame_count());

  return std::optional<meta::BatchMeta>(detections_meta);
}

std::vector<DetectorSettingsValues> FlareinspectionWorkload::get_settings_for_inference(
    const frames::IBatchedFrames &frames) const {
  static const DetectorSettingsValues all_frames_settings{
      static_settings_.global_min_detection_threshold, static_settings_.iou_threshold, static_settings_.use_history,
      static_settings_.max_detections, static_settings_.classes_to_detect};
  const size_t batch_size = frames.get_frame_count();

  return std::vector<DetectorSettingsValues>(batch_size, all_frames_settings);
}

FlareinspectionWorkload::ROI_data FlareinspectionWorkload::get_entire_frame_roi_data(
    const frames::AFrame &frame) const {
  const AbsoluteBox entire_frame_box{AbsolutePoint(0, 0),
                                     AbsolutePoint(frame.get_resolution().width, frame.get_resolution().height)};
  return ROI_data{FlareInspectionSettings::default_frame_id, entire_frame_box, entire_frame_box,
                  frame.get_resolution()};
}

void FlareinspectionWorkload::fill_batch_meta(const std::vector<DetectedObjects> &batched_detections,
                                              const frames::IBatchedFrames &frames, meta::BatchMeta &batch_meta,
                                              const std::vector<ROI_data> &rois_data) const {
  if (batched_detections.size() != frames.get_frame_count()) {
    Log::error(
        LOG_TAG,
        fmt::format("Cannot put detections to metadata - size does not match. Got: detections sets: {}, frames: {}",
                    batched_detections.size(), frames.get_frame_count()));
    throw NoctuaiError("Could not process detector");
  }

  auto batch_size = batched_detections.size();
  for (auto i = 0; i < batch_size; ++i) {
    const auto &frame = frames[i];
    const auto &roi_data = rois_data[i];
    fill_frame_meta(batched_detections[i], batch_meta[frame.source_stream_uuid], roi_data);
  }
}

void FlareinspectionWorkload::fill_frame_meta(const DetectedObjects &detected_objects, meta::FrameMeta &frame_meta,
                                              const ROI_data &roi_data) const {
  FlareInspectionSingleRoiResult single_roi_meta{roi_data.id};
  single_roi_meta.fire_result =
      fill_fire_or_smoke_meta(detected_objects, ObjectLabel::FLARE_FIRE,
                              frame_meta.telemetry.flareinspection->settings->fire_threshold, roi_data);
  single_roi_meta.smoke_result =
      fill_fire_or_smoke_meta(detected_objects, ObjectLabel::FLARE_SMOKE,
                              frame_meta.telemetry.flareinspection->settings->smoke_threshold, roi_data);

  frame_meta.telemetry.flareinspection->value.push_back(single_roi_meta);
}

FlareDetectionResult FlareinspectionWorkload::fill_fire_or_smoke_meta(const DetectedObjects &detected_objects,
                                                                      const ObjectLabel label,
                                                                      const float real_threshold,
                                                                      const ROI_data &roi_data) const {
  FlareDetectionResult result{};

  // check if detected object is inside original ROI, not only in calculated inference area
  auto inside_roi_filter = [&roi_data](const DetectedObject &detection) -> bool {
    const auto detected_bbox_on_entire_frame =
        AbsoluteBox{(roi_data.calculated_inference_area.top_left + detection.absolute_box.top_left),
                    detection.absolute_box.width, detection.absolute_box.height};

    return roi_data.bbox_on_original_frame.is_inside(detected_bbox_on_entire_frame.get_center_point());
  };

  auto first_correct_label = std::find_if(detected_objects.begin(), detected_objects.end(),
                                          [&inside_roi_filter, label](const DetectedObject &detection) {
                                            return detection.label == label && inside_roi_filter(detection);
                                          });

  auto comparator = [&inside_roi_filter, label](const DetectedObject &lhs, const DetectedObject &rhs) -> bool {
    if (rhs.label == label && lhs.confidence < rhs.confidence && inside_roi_filter(rhs)) {
      return true;
    }
    return false;
  };

  auto max_detection = std::max_element(first_correct_label, detected_objects.end(), comparator);

  if (max_detection != detected_objects.end()) {
    result.score = max_detection->confidence;

    if (max_detection->confidence >= real_threshold) {
      auto detected_bbox_on_entire_frame =
          AbsoluteBox{(roi_data.calculated_inference_area.top_left + max_detection->absolute_box.top_left),
                      max_detection->absolute_box.width, max_detection->absolute_box.height};
      adjust_detection_bbox_to_monitoring_zone(detected_bbox_on_entire_frame, roi_data.bbox_on_original_frame);
      result.suspected_box = detected_bbox_on_entire_frame / (roi_data.origin_frame_resolution);
      result.status = DetectionStatus::DETECTED;
    }
  }

  return result;
}

void FlareinspectionWorkload::adjust_detection_bbox_to_monitoring_zone(AbsoluteBox &detection_bbox,
                                                                       const AbsoluteBox &monitoring_zone_bbox) const {
  Range<int> x_coordinates_range{monitoring_zone_bbox.x1, monitoring_zone_bbox.x2};
  Range<int> y_coordinates_range{monitoring_zone_bbox.y1, monitoring_zone_bbox.y2};
  detection_bbox = detection_bbox.clamp(x_coordinates_range, y_coordinates_range);
}
}
