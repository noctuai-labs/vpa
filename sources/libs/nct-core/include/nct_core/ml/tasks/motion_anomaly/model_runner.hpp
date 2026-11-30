#pragma once

#include <nct_core/ml/model_runner.hpp>
#include <nct_core/frames/frames.hpp>
#include <nct_core/ml/model_instance.hpp>
#include <nct_core/batch_buffer.hpp>

namespace nct::ml {

using FrameID = uint32_t;

struct MotionAnomalyScore {
  double anomaly_distance_;
  bool is_anomaly_;
};

using MotionAnomalyResult = std::map<FrameID, std::vector<MotionAnomalyScore>>;

class IMotionAnomalyModelRunner : public AModelRunner {
 public:
  virtual MotionAnomalyResult classify(frames::IBatchedFrames &batched_frames, frames::IBatchedFrames &previous_frames,
                                       const meta::Detections &current_batch_detections) = 0;
};

}