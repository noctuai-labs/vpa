#pragma once
#include "nct_core/ml/common/object_label.hpp"
#include <unordered_set>

namespace nct::ml {

struct DetectorSettings {
  float detection_threshold = 0.5f;
  std::unordered_set<ObjectLabel> detected_classes{ObjectLabel::PERSON};

  bool operator==(const DetectorSettings &rhs) const {
    return std::tie(detection_threshold, detected_classes) == std::tie(rhs.detection_threshold, rhs.detected_classes);
  }
  bool operator!=(const DetectorSettings &rhs) const { return !(rhs == *this); }
};

struct DetectorSettingsValues {
  float detection_threshold = 0.5f;
  float iou_threshold = 0.5f;
  bool use_history = false;
  int max_detections = 15;

  std::unordered_set<ObjectLabel> classes = {ObjectLabel::PERSON};

  explicit DetectorSettingsValues(float detection_threshold, float iou_threshold, bool use_history, int max_detections,
                                  const std::unordered_set<ObjectLabel> &classes)
      : detection_threshold(detection_threshold),
        iou_threshold(iou_threshold),
        use_history(use_history),
        max_detections(max_detections),
        classes(classes){};
};

class DetectedClassesSerializer : public Serializer<std::unordered_set<ObjectLabel>> {
 public:
  nlohmann::json to_json(const std::unordered_set<ObjectLabel> &detected_classes) const override;
  std::unordered_set<ObjectLabel> from_json(const nlohmann::json &content) const override;

 private:
  ObjectLabelSerializer object_label_serializer_;
};

class DetectorSettingsSerializer : public Serializer<DetectorSettings> {
 public:
  nlohmann::json to_json(const DetectorSettings &item) const override;
  DetectorSettings from_json(const nlohmann::json &json_object) const override;

 private:
  DetectedClassesSerializer detected_classes_serializer_;
};

}