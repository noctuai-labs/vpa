#include "nct_detectors/postprocessing/candidate_parser.hpp"
#include <nct_core/log.hpp>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "DetectorCandidateParser";
}

CandidatesByClassID CandidateParserFromSeparateTensors::parse(const Tensor2D<float> &boxes,
                                                              const Tensor1D<int> &classes,
                                                              const Tensor1D<float> &scores,
                                                              const CandidateParserSettings &settings) const {
  Log::debug(LOG_TAG, "Extracting detection candidates - single frame only");

  if (boxes.shape()[1] != 4) {
    Log::error("Cannot parse box - invalid shape");
    throw InvalidArgument("Cannot parse boxes from tensor");
  }

  auto candidates_by_class = CandidatesByClassID();
  const auto model_output_length = scores.shape()[0];

  for (auto idx = 0; idx < model_output_length; idx++) {
    if (scores[idx] < settings.detection_threshold) continue;

    const ObjectLabel object_class = label_mapper_->get_object_class(classes[idx]);
    if (settings.detected_classes.find(object_class) == settings.detected_classes.end()) continue;

    const auto &box_coords = boxes[idx];

    Rect<float> bbox;
    if (scale_boxes_to_detector_resolution_) {
      bbox = Rect<float>(box_coords[1] * static_cast<float>(detector_input_res_.width),
                         box_coords[0] * static_cast<float>(detector_input_res_.height),
                         box_coords[3] * static_cast<float>(detector_input_res_.width),
                         box_coords[2] * static_cast<float>(detector_input_res_.height));
    } else {
      bbox = Rect<float>(box_coords[1], box_coords[0], box_coords[3], box_coords[2]);
    }

    candidates_by_class[classes[idx]].push_back(create_detection(bbox, scores[idx], object_class));
  }

  return candidates_by_class;
}

CandidatesByClassID CandidateParserFromSeparateTensors::parse(const Tensor2D<float> &boxes,
                                                              const Tensor1D<int> &classes,
                                                              const Tensor1D<float> &scores,
                                                              const CandidateParserSettings &settings,
                                                              const CandidatesByClassID &previous) const {
  Log::debug(LOG_TAG, "Extracting detection candidates - aware of previous result");

  if (boxes.shape()[1] != 4) {
    Log::error("Cannot parse box - invalid shape");
    throw InvalidArgument("Cannot parse boxes from tensor");
  }

  const auto &confidence_enhancement_settings = settings.confidence_enhancement_settings;

  auto candidates_by_class = CandidatesByClassID();
  const auto model_output_length = scores.shape()[0];

  for (auto idx = 0; idx < model_output_length; idx++) {
    const ObjectLabel object_class = label_mapper_->get_object_class(classes[idx]);
    if (settings.detected_classes.find(object_class) == settings.detected_classes.end()) continue;
    auto score = scores[idx];
    if (score < confidence_enhancement_settings.min_score) continue;
    const auto &box_coords = boxes[idx];

    Rect<float> bbox;
    if (scale_boxes_to_detector_resolution_) {
      bbox = Rect<float>(box_coords[1] * static_cast<float>(detector_input_res_.width),
                         box_coords[0] * static_cast<float>(detector_input_res_.height),
                         box_coords[3] * static_cast<float>(detector_input_res_.width),
                         box_coords[2] * static_cast<float>(detector_input_res_.height));
    } else {
      bbox = Rect<float>(box_coords[1], box_coords[0], box_coords[3], box_coords[2]);
    }

    DetectedObject candidate{create_detection(bbox, scores[idx], object_class)};

    if (score >= settings.detection_threshold) {
      candidates_by_class[classes[idx]].push_back(candidate);
    } else {
      auto best_match = find_best_matched_from_history(candidate, classes[idx], previous,
                                                       settings.confidence_enhancement_settings.iou_threshold);
      if (best_match.has_value()) {
        candidate.confidence = score * (1.0f - settings.confidence_enhancement_settings.previous_score_weight) +
                               best_match->confidence * confidence_enhancement_settings.previous_score_weight;

        candidates_by_class[classes[idx]].push_back(candidate);
      }
    }
  }

  return candidates_by_class;
}

DetectedObject CandidateParserFromSeparateTensors::create_detection(const Rect<float> &bbox, const float score,
                                                                    ObjectLabel class_label) const {
  const auto absolute_box = AbsoluteBox(Point<int>(static_cast<int>(bbox.x1), static_cast<int>(bbox.y1)),
                                        Point<int>(static_cast<int>(bbox.x2), static_cast<int>(bbox.y2)));
  const auto relative_box = absolute_box / detector_input_res_;

  return DetectedObject{class_label, score, absolute_box, relative_box};
}

std::optional<DetectedObject> CandidateParserFromSeparateTensors::find_best_matched_from_history(
    const DetectedObject &candidate, const int class_id, const CandidatesByClassID &previous,
    float iou_threshold) const {
  if (auto it = previous.find(class_id); it != previous.end()) {
    return CandidateParserFromSeparateTensors::find_max_iou_box(candidate, it->second, iou_threshold);
  }
  return std::nullopt;
}

std::optional<DetectedObject> CandidateParserFromSeparateTensors::find_max_iou_box(
    const DetectedObject &candidate, const DetectedObjects &previous_candidates, float iou_threshold) const {
  auto iou_scores = std::vector<float>();
  iou_scores.reserve(previous_candidates.size());

  std::transform(previous_candidates.begin(), previous_candidates.end(), std::back_inserter(iou_scores),
                 [&candidate](const DetectedObject &previous_candidate) {
                   return AbsoluteBox::iou(previous_candidate.absolute_box, candidate.absolute_box);
                 });

  auto max_element = std::max_element(iou_scores.begin(), iou_scores.end());
  if (max_element != iou_scores.end() && *max_element >= iou_threshold) {
    return previous_candidates[std::distance(iou_scores.begin(), max_element)];
  } else {
    return std::nullopt;
  }
}

/*
float calc_new_score(float max_seen_score, const CandidateParserSettings &settings) {
  auto &prev_score_weight = settings.confidence_enhancement_settings.previous_score_weight;
  auto num = prev_score_weight * max_seen_score - settings.detection_threshold;
  auto denum = 1.0f - prev_score_weight;

  if (denum == 0.0f) throw InvalidArgument("NMS previous score weight cannot be equal to 1.0f.");
  return (num <= 0) ? 0.0f : std::min(num / denum, settings.detection_threshold);
}

bool candidate_score_comparator(const DetectedObject &d1, const DetectedObject &d2) {
  return d1.confidence < d2.confidence;
}

std::map<int, float> NMSEnchancementNewConfidenceCalculator::get_thresholds(const CandidatesByClassID &previous,
                                                                            const CandidateParserSettings &settings) {
  auto min_scores = std::map<int, float>();

  for (auto class_id : settings.detected_classes) {
    if (auto it = previous.find(class_id); it != previous.end()) {
      const auto &detections = it->second;
      auto max_seen = std::max_element(detections.begin(), detections.end(), candidate_score_comparator);
      min_scores[class_id] = calc_new_score(max_seen->score, settings);
    } else {
      min_scores[class_id] = settings.detection_threshold;
    }
  }

  return min_scores;
}
*/

}