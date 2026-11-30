#include "nct_plugin_common/inset_extractor.hpp"
#include <nct_opencv/frames/transformers/extractor.hpp>
#include <nct_core/log.hpp>
#include <fmt/format.h>

namespace nct {

using frames::BoxesToExtract;
using frames::opencv::Extractor;

InsetExtractor::InsetExtractor(const DetectionFilterFn &filter_fn, const BoxTransformFn &transform_box_fn)
    : filter_fn_(filter_fn), transform_box_fn_(transform_box_fn), extractor_(std::make_unique<Extractor>()) {}

FrameInsets InsetExtractor::create_insets(IBatchBuffer &batch_buffer) const {
  auto frame_insets = FrameInsets();
  const auto &batch_meta = batch_buffer.read_meta();
  const auto &batch_frames = batch_buffer.get_frames();
  auto filtered_detections = std::vector<DetectionFromStream>();
  auto regions_to_extract_from_batch = std::vector<BoxesToExtract>(batch_frames->get_frame_count());

  for (auto frame_idx = 0; frame_idx < batch_frames->get_frame_count(); frame_idx++) {
    auto &frame = (*batch_frames)[frame_idx];
    const auto stream_uuid = frame.source_stream_uuid;

    auto frame_meta = batch_meta[stream_uuid];
    if (!frame_meta.telemetry.detector) {
      continue;
    }
    auto &detections = frame_meta.telemetry.detector->value.objects;
    for (const auto &detection : detections) {
      if (filter_fn_(detection, frame)) {
        filtered_detections.emplace_back(stream_uuid, detection);
        regions_to_extract_from_batch[frame_idx].emplace_back(transform_box_fn_(detection.absolute_box, frame));
      }
    }
  }

  return FrameInsets{extractor_->extract_regions(*batch_frames, regions_to_extract_from_batch), filtered_detections};
}

size_t FrameInsets::size() const { return frames->get_frame_count(); }

std::map<UUID, uint32_t> FrameInsets::get_num_frames_per_stream() const {
  std::map<UUID, uint32_t> result;

  std::for_each(detections.begin(), detections.end(), [&result](const auto &pair) { result[pair.first]++; });

  return result;
}

[[nodiscard]] bool person_filter(const ml::DetectedObject &detection, const frames::AFrame &src_frame) {
  return (detection.label == ml::ObjectLabel::PERSON);
}

[[nodiscard]] AbsoluteBox get_exact_box(const AbsoluteBox &absolute_box, const frames::AFrame &src_frame) {
  return absolute_box;
};

}