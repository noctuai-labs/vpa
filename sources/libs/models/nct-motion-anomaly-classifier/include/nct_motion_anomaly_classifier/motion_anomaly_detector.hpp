//
// Created by mkuprowski on 04.08.22.
//

#pragma once

#include "nct_core/ml/tasks/motion_anomaly.hpp"
#include <nct_core/frames/transformers/resizer.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/color_transformer.hpp>

namespace nct::ml::motion_anomaly {
class MotionAnomalyDetector : public IMotionAnomalyModelRunner {
 public:
  MotionAnomalyDetector(const uint32_t max_batch_size, float anomaly_threshold = 2.46f);

  MotionAnomalyResult classify(frames::IBatchedFrames &batched_frames, frames::IBatchedFrames &previous_frames,
                               const meta::Detections &current_batch_detections) override;
  float get_anomaly_threshold() const { return anomaly_threshold_; };

 private:
  std::unique_ptr<frames::IResizer> resizer_;
  frames::opencv::BatchedFrames current_set_resized_;
  Resolution target_frames_resolution_;
  frames::transformers::opencv::ColorTransformer color_transformer_;
  uint32_t max_batch_size_;
  float anomaly_threshold_;
};
}
