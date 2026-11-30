#include "nct_core/frames/transformers/resizer.hpp"
#include <fmt/format.h>

namespace nct::frames {

GeometryTransformerPtrVector IResizer::resize(const IBatchedFrames &src, IBatchedFrames &dst, Interpolation method) const {
  const auto batch_size = src.get_frame_count();
  if (dst.get_frame_count() < batch_size) {
    throw InvalidArgument(fmt::format("Cannot resize into batched frames of smaller size. Got: {} and {}",
                                      batch_size,
                                      dst.get_frame_count()));
  }

  auto result_transform_vector = GeometryTransformerPtrVector();
  result_transform_vector.reserve(batch_size);

  for (auto i = 0; i < batch_size; i++) {
    result_transform_vector.push_back(resize(src[i], dst[i], method));
  }
  dst.filled = batch_size;

  return result_transform_vector;
}

}