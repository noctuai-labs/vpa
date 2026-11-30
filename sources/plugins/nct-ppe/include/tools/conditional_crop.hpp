#pragma once

#include <cmath>
#include <nct_core/geometry/primitives.hpp>
#include <vector>

namespace nct {
struct ConditionalCropParameters {
  double min_shape_ratio;
  double min_shape_ratio_after_crop;
  double crop_fraction_top;
  double crop_fraction_bottom;
};

int calculate_new_height(int height, int width, double crop_fraction, double min_shape_ratio_after_crop);

AbsoluteBox conditional_crop(
    const AbsoluteBox &box,
    const ConditionalCropParameters &crop_params
);
}
