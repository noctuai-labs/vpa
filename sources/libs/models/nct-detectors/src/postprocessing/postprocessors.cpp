#include <nct_detectors/postprocessing/nms_runner.hpp>
#include <nct_detectors/postprocessing/postprocessors.hpp>
#include <nct_core/exceptions.hpp>
#include <nct_core/log.hpp>

#include <fmt/format.h>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "DetectorPostprocessor";
}

std::set<int> transform_class_labels_set(const std::unordered_set<ObjectLabel> &object_labels,
                                         const LabelMapper &mapper) {
  std::set<int> labels;

  std::transform(object_labels.begin(), object_labels.end(), std::inserter(labels, labels.end()),
                 [&mapper](const ObjectLabel &object_label) { return mapper.get_class_id(object_label); });
  return labels;
}

SeparateTensorsDetectorPostprocessor::SeparateTensorsDetectorPostprocessor(std::unique_ptr<LabelMapper> label_mapper,
                                                                           const Resolution &detector_input_res,
                                                                           bool scale_boxes_to_detector_resolution)
    : candidate_parser(std::move(label_mapper), detector_input_res, scale_boxes_to_detector_resolution) {}

std::vector<DetectedObjects> SeparateTensorsDetectorPostprocessor::run(
    const DetectorSeparateTensors &tensors, const frames::IBatchedFrames &batched_frames,
    const std::vector<DetectorSettingsValues> &settings) {
  auto batch_size = batched_frames.get_frame_count();
  Log::debug(LOG_TAG, fmt::format("Running detector postprocessor (separate tensors) for batch size: {}", batch_size));

  check_tensors_batch(tensors, batch_size, settings);
  auto batched_detections = std::vector<DetectedObjects>(batch_size);

  for (auto batch_idx = 0; batch_idx < batch_size; batch_idx++) {
    const auto &frame_settings = settings[batch_idx];
    batched_detections[batch_idx] = run(tensors.boxes[batch_idx], tensors.classes[batch_idx], tensors.scores[batch_idx],
                                        batched_frames[batch_idx], frame_settings);
    Log::debug(LOG_TAG, fmt::format("Found: {} detections for a frame [batch_idx: {}]",
                                    batched_detections[batch_idx].size(), batch_idx));
  }

  return batched_detections;
}

DetectedObjects SeparateTensorsDetectorPostprocessor::run(const Tensor2D<float> &boxes, const Tensor1D<int> &classes,
                                                          const Tensor1D<float> &scores, const frames::AFrame &frame,
                                                          const DetectorSettingsValues &settings) const {
  Log::debug(LOG_TAG, fmt::format("Running detector postprocessor for stream: {}", frame.source_stream_uuid));

  auto parser_settings = CandidateParserSettings{settings.detection_threshold, settings.classes};
  auto &history_entity = detection_history[frame.source_stream_uuid];

  auto candidates_by_class = (settings.use_history)
                                 ? candidate_parser.parse(boxes, classes, scores, parser_settings, history_entity)
                                 : candidate_parser.parse(boxes, classes, scores, parser_settings);

  auto detections = DetectedObjects();
  history_entity = CandidatesByClassID();
  for (auto &candidates_item : candidates_by_class) {
    auto class_id = candidates_item.first;
    auto &candidates = candidates_item.second;
    NMSRunner::run(candidates, settings.iou_threshold, settings.max_detections);

    history_entity[class_id] = candidates;
    for (const auto &candidate : candidates) {
      detections.push_back(candidate);
    }
  }

  return detections;
}

void SeparateTensorsDetectorPostprocessor::check_tensors_batch(const DetectorSeparateTensors &tensors, int batch_size,
                                                               const std::vector<DetectorSettingsValues> &settings) {
  if (tensors.boxes.shape()[0] < batch_size || tensors.classes.shape()[0] < batch_size ||
      tensors.scores.shape()[0] < batch_size || settings.size() < batch_size) {
    throw InvalidArgument("Tensor shape does not match the batch size");
  }
}

}