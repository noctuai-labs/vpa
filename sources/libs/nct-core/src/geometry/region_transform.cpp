#include "nct_core/geometry/region_transform.hpp"

namespace nct {

ARegionTransformation::ARegionTransformation(Rect<float> &&input_region, Rect<float> &&target_region) :
    input_region(std::move(input_region)),
    target_region(std::move(target_region)) {

}

StraightforwardRegionTransformation::StraightforwardRegionTransformation(Rect<float> &&input_region,
                                                                         Rect<float> &&target_region) :
    ARegionTransformation(std::move(input_region), std::move(target_region)) {
  x_ratio = target_region.width / input_region.width;
  y_ratio = target_region.height / input_region.height;
}

Point<float> StraightforwardRegionTransformation::from_target(const Point<float> &point_in_target) const {
  return Point<float>(
      point_in_target.x / x_ratio + input_region.x1,
      point_in_target.y / y_ratio + input_region.y1
  );
}

Rect<float> StraightforwardRegionTransformation::from_target(const Rect<float> &rect_in_target) const {
  return Rect<float>(
      from_target(rect_in_target.top_left),
      from_target(rect_in_target.bottom_right)
  );
}
Rect<float> StraightforwardRegionTransformation::get_target_transform_region() const {
  return target_region;
}
}
