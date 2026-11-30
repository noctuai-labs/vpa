//
// Created by mkuprowski on 02.08.22.
//
#include "nct_motion_anomaly/motion_anomaly_workload.hpp"
#include <nct_motion_anomaly_classifier/model_runner_factory.hpp>
#include <nct_core/exceptions.hpp>

namespace nct {

void MotionAnomalyWorkload::initialize() {
  motion_anomaly_model_runner_ = ml::MotionAnomalyModelRunnerFactory::get(static_settings_.anomaly_threshold);
}
std::optional<ml::meta::BatchMeta> MotionAnomalyWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  const auto& all_frames = batch_buffer.get_frames();
  const auto& filtered_frames = all_frames->filter(analytic_settings_.enabled_streams);

  const auto &batch_size = filtered_frames->get_frame_count();
  if (batch_size > 1) {
    throw NoctuaiError("This plugin doesn't currently support more than one stream at the time!");
  }

  auto current_frames = filtered_frames->clone();
  auto current_metadata = batch_buffer.read_meta();
  auto motion_anomaly_metadata = current_metadata.create_empty_matching();

  const auto &detections = current_metadata[0].detections;
  if (filtered_frames->get_frame_count() == 0)
    return std::nullopt;

  if (is_first_frame_) {
    is_first_frame_ = false;
    previous_frames_ = filtered_frames->clone();
    return std::nullopt;
  };

  auto detection_results = motion_anomaly_model_runner_->classify(*current_frames, *previous_frames_, detections);

  previous_frames_ = filtered_frames->clone();

  //Add metadata for detections
  uint32_t detection_result_count{0};
  for (auto &detection : detections) {
    auto &results_for_frame = detection_results.at(0);
    auto &detection_result = results_for_frame.at(detection_result_count++);
    nct::Log::info(fmt::format("MOTION_ANOMALY: anomaly: {}, anomaly score: {}",
                                   detection_result.is_anomaly_,
                                   detection_result.anomaly_distance_));
    auto new_detection = ml::meta::Detection(detection);
    new_detection.properties.motion_anomaly = ml::meta::MotionAnomaly(
        detection_result.is_anomaly_ ? ml::DetectionStatus::DETECTED
                                     : ml::DetectionStatus::NOT_DETECTED,
        detection_result.anomaly_distance_
    );
  }

  return std::optional<ml::meta::BatchMeta>(motion_anomaly_metadata);
}
}