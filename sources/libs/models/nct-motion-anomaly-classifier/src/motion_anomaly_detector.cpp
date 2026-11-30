//
// Created by mkuprowski on 04.08.22.
//
#include "nct_motion_anomaly_classifier/motion_anomaly_detector.hpp"
#include <opencv2/cudaimgproc.hpp>
#include <opencv2/cudaarithm.hpp>
#include <opencv2/cudaoptflow.hpp>
#include <nct_core/exceptions.hpp>
#include <nct_opencv/frames/transformers/resizer.hpp>
#include "../include/nct_motion_anomaly_classifier/standard_scaler.hpp"
#include "../include/nct_motion_anomaly_classifier/cluster_model.hpp"

namespace nct::ml::motion_anomaly {

std::vector<double> mat_to_vect(const cv::cuda::GpuMat &input_mat) {
  std::vector<double> matrix_vals;
  cv::Mat cpu_mat;
  input_mat.download(cpu_mat);
  auto reshaped = cpu_mat.reshape(0, 1);
  reshaped.copyTo(matrix_vals);
  return matrix_vals;
}

double get_percentile(const cv::cuda::GpuMat &input_mat, float percentile) {
  auto matrix_vals = mat_to_vect(input_mat);
  int index = (float) matrix_vals.size() * (percentile / 100.0f);
  std::sort(matrix_vals.begin(), matrix_vals.end());
  return matrix_vals[index];
}

double median_mat(const cv::cuda::GpuMat &input_mat) {
  auto matrix_vals = mat_to_vect(input_mat);
  std::sort(matrix_vals.begin(), matrix_vals.end());
  //std::nth_element(matrix_vals.begin(), matrix_vals.begin() + matrix_vals.size() / 2, matrix_vals.end());
  return matrix_vals[matrix_vals.size() / 2];
}

MotionAnomalyResult MotionAnomalyDetector::classify(frames::IBatchedFrames &batched_frames,
                                                    frames::IBatchedFrames &previous_frames,
                                                    const meta::Detections &current_batch_detections) {
  MotionAnomalyResult result_map;

  if (current_batch_detections.size() == 0)
    return result_map;

  //color_transformer_.to_grayscale_in_place(batched_frames);
  // color_transformer_.to_grayscale_in_place(previous_frames);
  //HACK, narazie wiemy, że stream bedzie jeden, z jakiegoś powodu jak uzywam color transfomera openCv ma z tym potem problem, a niby działa tak samo...
  auto &src_img = dynamic_cast<nct::frames::opencv::Frame &>(batched_frames[0]).get_frame_data();
  auto &prev_img = dynamic_cast<nct::frames::opencv::Frame &>(previous_frames[0]).get_frame_data();
  cv::cuda::cvtColor(src_img, src_img, cv::COLOR_RGB2GRAY);
  if (prev_img.type() != CV_8UC1) {
    cv::cuda::cvtColor(prev_img, prev_img, cv::COLOR_RGB2GRAY);
  }

  //1. Resize to (240,135) both sets
  auto current_set_resized =
      frames::opencv::BatchedFrames(max_batch_size_, target_frames_resolution_, frames::buffer::PixelType::UINT8_RGB);
  auto previous_set_resized =
      frames::opencv::BatchedFrames(max_batch_size_, target_frames_resolution_, frames::buffer::PixelType::UINT8_RGB);
  auto current_transformations = resizer_->resize(batched_frames, current_set_resized, frames::Interpolation::BILINEAR);
  auto previous_transformations = resizer_->resize(previous_frames, previous_set_resized, frames::Interpolation::BILINEAR);

  auto optical_flow =
      cv::cuda::FarnebackOpticalFlow::create(3, 0.5, false, 15, 3, 5, 1.2, 0); //Parameters from original python code

  if (current_set_resized.get_frame_count() != previous_set_resized.get_frame_count()) {
    throw nct::NoctuaiError("Size of previous and current datasets doesn't match!");
  }

  StandardScaler scaler;
  for (auto index = 0; index < current_set_resized_.get_frame_count(); index++) {

    //2. Optical flow on this vs last frame (using dense optical flow, Farneback method https://docs.opencv.org/4.4.0/d4/dee/tutorial_optical_flow.html
    // https://docs.opencv.org/4.x/d9/d30/classcv_1_1cuda_1_1FarnebackOpticalFlow.html)
    // USe gpu version but cpu tutorial can help
    auto &source_mat = dynamic_cast<nct::frames::opencv::Frame &>(current_set_resized[index]).get_frame_data();
    auto &prev_mat = dynamic_cast<nct::frames::opencv::Frame &>(previous_set_resized[index]).get_frame_data();

    //We have to do this again to convert to 8UC1, coudl mess up image a little bit even if original is still grayscale but in 8Uc3 instead
    if (source_mat.type() != CV_8UC1) {
      cv::cuda::cvtColor(source_mat, source_mat, cv::COLOR_RGB2GRAY);
    }
    if (prev_mat.type() != CV_8UC1) {
      cv::cuda::cvtColor(prev_mat, prev_mat, cv::COLOR_RGB2GRAY);
    }

    cv::cuda::GpuMat optical_flow_res(prev_mat.size(), CV_32FC2);
    optical_flow->calc(source_mat, prev_mat, optical_flow_res);

    cv::cuda::GpuMat flow_parts[2];
    cv::cuda::split(optical_flow_res, flow_parts);
    cv::cuda::GpuMat magnitude, angle;
    cv::cuda::cartToPolar(flow_parts[0], flow_parts[1], magnitude, angle, false);

    const auto &transformation = current_transformations.at(index);

    std::vector<nct::ml::MotionAnomalyScore> scores;
    Observation values_for_detection;
    MotionAnomalyScore score;
    for (auto&  detection : current_batch_detections) {
      auto detection_box = detection.object.bbox;
      detection_box = transformation->to_resized_space(detection_box);
      auto detection_magnitude = magnitude(cv::Range(detection_box.top_left.y, detection_box.bottom_right.y),
                                           cv::Range(detection_box.top_left.x, detection_box.bottom_right.x));
      auto detection_angle = angle(cv::Range(detection_box.top_left.y, detection_box.bottom_right.y),
                                   cv::Range(detection_box.top_left.x, detection_box.bottom_right.x));

      values_for_detection.size_ = detection_box.width * detection_box.height;
      values_for_detection.direction_ = median_mat(detection_angle);
      values_for_detection.velocity_ = get_percentile(detection_magnitude, 80);

      scaler.scale_observation(values_for_detection);
      score.anomaly_distance_ = get_cumulative_distance_to_n_nearest_clusters(values_for_detection, 2);
      score.is_anomaly_ = score.anomaly_distance_ > anomaly_threshold_ ? true : false;
      scores.push_back(score);
    }
    result_map[index] = scores;
  }

  return result_map;
}

MotionAnomalyDetector::MotionAnomalyDetector(const uint32_t max_batch_size, float anomaly_threshold) {
  max_batch_size_ = max_batch_size;
  resizer_ = std::make_unique<frames::opencv::StraightforwardResizer>();
  target_frames_resolution_ = Resolution(240, 135);
  anomaly_threshold_ = anomaly_threshold;
  current_set_resized_ =
      frames::opencv::BatchedFrames(max_batch_size, target_frames_resolution_, frames::buffer::PixelType::UINT8_RGB);
}

}