#pragma once

namespace nct::settings {

struct DetectorStaticSettings {
  float iou_threshold = 0.4f;
  bool use_history = false;
  unsigned int max_detections = 15;
};

}