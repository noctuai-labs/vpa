#pragma once
#include <nct_core/ml/common/detected_object.hpp>

namespace nct::ml {

class NMSRunner {
 public:
  static void run(DetectedObjects &candidates, const float iou_threshold = 0.4f,
                  const unsigned int max_detections = 10);

 private:
  // if we compare 2 detection boxes and the smaller one is even smaller than iou_threshold we have to handle this case
  // separately, i.e. calculate intersection are to area of the smaller box and compare the result with  iou_threshold
  static constexpr float iou_threshold_scaling_factor{1.15};
};

}