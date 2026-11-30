#pragma once
#include "label_mapper.hpp"
#include <nct_core/geometry/region_transform.hpp>
#include <nct_core/ml/tensor.hpp>
#include <nct_core/ml/common/detected_object.hpp>
#include <nct_settings/analytics/detector.hpp>

#include <map>
#include <set>

namespace nct::ml {

struct ConfidenceEnhancementSettings {
  float iou_threshold = 0.73f;
  float previous_score_weight = 0.95;
  float min_score = 0.03f;
};

struct CandidateParserSettings {
  float detection_threshold;
  std::unordered_set<ObjectLabel> detected_classes;
  ConfidenceEnhancementSettings confidence_enhancement_settings = {};
};

using CandidatesByClassID = std::map<int, DetectedObjects>;

/**
 * Class that is responsible for reading the three detector's output tensors.
 * Those outputs are described in detail in `parse` method description.
 *
 * Note: Candidate Parser also filters the objects to save on unnecessary object creations
 * - it can be quite a lot of them, for instance: Yolov5s model produces over 12k possible objects,
 * after setting the minimal confidence level and class of interest to PERSON the possible object
 * count went down to 30ish (for 3 persons in the scene).
 */
class CandidateParserFromSeparateTensors {
 public:
  explicit CandidateParserFromSeparateTensors(std::unique_ptr<LabelMapper> label_mapper,
                                              const Resolution &detector_input_res,
                                              bool scale_boxes_to_detector_resolution)
      : label_mapper_(std::move(label_mapper)),
        detector_input_res_(detector_input_res),
        scale_boxes_to_detector_resolution_(scale_boxes_to_detector_resolution) {}

  /**
   * Reads the output tensors from the detector method checks for all detections that are present
   * in output and validates it against class, confidence and box (in the future).
   *
   * @param boxes - boxes tensor 3D [N x 4]
   * @param classes - classes tensor 1D [N]
   * @param scores - scores tensor 1D [N]
   * @return Vectors of the Detection candidates that passed the validation grouped by predicted class ID.
   */
  [[nodiscard]] std::map<int, DetectedObjects> parse(const Tensor2D<float> &boxes, const Tensor1D<int> &classes,
                                                     const Tensor1D<float> &scores,
                                                     const CandidateParserSettings &settings) const;

  [[nodiscard]] std::map<int, DetectedObjects> parse(const Tensor2D<float> &boxes, const Tensor1D<int> &classes,
                                                     const Tensor1D<float> &scores,
                                                     const CandidateParserSettings &settings,
                                                     const CandidatesByClassID &previous) const;

 private:
  DetectedObject create_detection(const Rect<float> &bbox, const float score, ObjectLabel class_label) const;
  std::optional<DetectedObject> find_best_matched_from_history(const DetectedObject &candidate, const int class_id,
                                                               const CandidatesByClassID &previous,
                                                               float iou_threshold) const;
  std::optional<DetectedObject> find_max_iou_box(const DetectedObject &candidate,
                                                 const DetectedObjects &previous_candidates, float iou_threshold) const;

  std::unique_ptr<LabelMapper> label_mapper_;
  Resolution detector_input_res_;
  bool scale_boxes_to_detector_resolution_;
};

// below class is not used anymore but it is left commented because maybe will be used in future
/*
class NMSEnchancementNewConfidenceCalculator {
 public:
  static std::map<int, float> get_thresholds(const std::map<int, DetectedObjects> &previous,
                                             const CandidateParserSettings &settings);
};
*/

}