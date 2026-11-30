#pragma once
#include <memory>
#include <functional>
#include "nct_core/ml/common/detected_object.hpp"
#include "nct_core/batch_buffer.hpp"
#include "nct_core/frames/frames.hpp"
#include "nct_core/utils/uuid.hpp"
#include "nct_core/frames/transformers/extractor.hpp"

namespace nct {

using BoxTransformFn = std::function<AbsoluteBox(const AbsoluteBox &, const frames::AFrame &src_frame)>;
using DetectionFilterFn = std::function<bool(const ml::DetectedObject &detection, const frames::AFrame &src_frame)>;
using DetectionFromStream = std::pair<UUID, ml::DetectedObject>;

struct FrameInsets {
  std::unique_ptr<frames::IBatchedFrames> frames;
  std::vector<DetectionFromStream> detections;

  [[nodiscard]] size_t size() const;
  std::map<UUID, uint32_t> get_num_frames_per_stream() const;
};

[[nodiscard]] AbsoluteBox get_exact_box(const AbsoluteBox &absolute_box, const frames::AFrame &src_frame);
[[nodiscard]] bool person_filter(const ml::DetectedObject &detection, const frames::AFrame &src_frame);

class InsetExtractor {
 public:
  explicit InsetExtractor(const DetectionFilterFn &filter_fn = person_filter,
                          const BoxTransformFn &transform_box_fn = get_exact_box);

  [[nodiscard]] FrameInsets create_insets(IBatchBuffer &batch_buffer) const;

 private:
  DetectionFilterFn filter_fn_;
  BoxTransformFn transform_box_fn_;
  std::unique_ptr<frames::IExtractor> extractor_;
};

}