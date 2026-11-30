#include "sequence_helpers.hpp"

namespace nct::ml::har {

[[nodiscard]] SkeletonSequence to_skeleton_sequence(const Tensor3D<float> &sequence_data) {
  auto sequence = SkeletonSequence();

  for (auto skeleton_idx = 0; skeleton_idx < sequence.max_length; skeleton_idx++) {
    auto points = pose::Skeleton::SkeletonPoints();
    for (auto point_idx = 0; point_idx < pose::Skeleton::length; point_idx++) {
      auto x = sequence_data[0][skeleton_idx][point_idx];
      auto y = sequence_data[1][skeleton_idx][point_idx];
      auto confidence = sequence_data[2][skeleton_idx][point_idx];

      auto coords = AbsolutePoint(
          static_cast<int>(x),
          static_cast<int>(y)
      );
      points[point_idx] = pose::SkeletonPoint{coords, confidence};
    }
    sequence.add_skeleton(pose::Skeleton(std::move(points)));
  }

  return sequence;
}

}