#pragma once

#include "nct_core/geometry/primitives.hpp"
#include "nct_core/frames/frames.hpp"

namespace nct {

[[nodiscard]] AbsoluteBox to_square_box(const AbsoluteBox &box, const frames::AFrame &src_frame) {
  const auto &src_resolution = src_frame.get_resolution();
  const auto edge = std::min(
      std::max(box.width, box.height),
      std::min(src_resolution.width, src_resolution.height)
  );

  auto new_max_left = src_resolution.width - edge;
  auto new_max_top = src_resolution.height - edge;

  auto center = box.get_center_point();

  auto new_left = std::min(std::max(center.x - edge / 2, 0), new_max_left);
  auto new_top = std::min(std::max(center.y - edge / 2, 0), new_max_top);

  return AbsoluteBox(
      Point(new_left, new_top),
      edge,
      edge
  );
}

}