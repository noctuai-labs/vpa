#include "nct_detectors/postprocessing/nms_runner.hpp"
#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <algorithm>

namespace {
constexpr std::string_view LOG_TAG = "NMS";
}

namespace nct::ml {
bool candidate_score_comparator(DetectedObject &a, DetectedObject &b) { return a.confidence > b.confidence; }

void NMSRunner::run(DetectedObjects &candidates, const float iou_threshold, const unsigned int max_detections) {
  auto original_size = candidates.size();
  Log::debug(LOG_TAG, fmt::format("Running NMS on a group of {} detections", original_size));
  int current_to_leave = 0;

  while (current_to_leave < candidates.size() && current_to_leave < max_detections) {
    auto first_iterator = std::next(std::begin(candidates), current_to_leave);
    std::sort(first_iterator, std::end(candidates), candidate_score_comparator);

    const auto &reference_bbox = candidates[current_to_leave].absolute_box;

    auto filter_if_iou_exceeds = [&reference_bbox, iou_threshold](const DetectedObject &other) {
      const auto &smaller_bbox = reference_bbox.area >= other.absolute_box.area ? other.absolute_box : reference_bbox;
      const auto &bigger_bbox = reference_bbox.area >= other.absolute_box.area ? reference_bbox : other.absolute_box;

      const float area_ratio = static_cast<float>(smaller_bbox.area) / static_cast<float>(bigger_bbox.area);
      // if we compare 2 detection boxes and the smaller one is even smaller than iou_threshold we have to handle this
      // case separately, i.e. calculate ratio of intersection area to area of the smaller box and compare the result
      // with iou_threshold
      if (area_ratio <= (iou_threshold_scaling_factor * iou_threshold)) {
        Log::debug(LOG_TAG, "Applied IOU algorithm for small boxes case");
        const float intersection = AbsoluteBox::intersection_area(reference_bbox, other.absolute_box);
        const float intersection_over_smaller =
            static_cast<float>(intersection) / static_cast<float>(smaller_bbox.area);
        return intersection_over_smaller > iou_threshold;
      } else {
        const float iou = AbsoluteBox::iou(reference_bbox, other.absolute_box);
        return iou > iou_threshold;
      }
    };

    auto remove_iterator = std::remove_if(std::next(first_iterator), std::end(candidates), filter_if_iou_exceeds);
    candidates.erase(remove_iterator, std::end(candidates));

    current_to_leave++;
  }

  if (candidates.size() > max_detections) {
    candidates.erase(std::next(std::begin(candidates), max_detections), std::end(candidates));
  }

  Log::debug(LOG_TAG, fmt::format("After NMS left: {} (was: {})", candidates.size(), original_size));
}
}