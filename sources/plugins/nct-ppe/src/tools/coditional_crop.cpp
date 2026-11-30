#include "tools/conditional_crop.hpp"

namespace nct {

int calculate_new_height(int height, int width, double crop_fraction, double min_shape_ratio_after_crop) {
  auto new_height = height * (1.0 - crop_fraction);
  auto restricted_new_height = std::max(new_height, min_shape_ratio_after_crop * width);
  return static_cast<int>(round(restricted_new_height));
}

AbsoluteBox conditional_crop(
    const AbsoluteBox &box,
    const ConditionalCropParameters &crop_params
) {

  double box_shape_ratio = static_cast<float>(box.height) / static_cast<float>(box.width);

  int new_height = box.height;
  auto result = box;

  if (box_shape_ratio > crop_params.min_shape_ratio) {

    if (crop_params.crop_fraction_top > 0) {
      new_height = calculate_new_height(
          box.height,
          box.width,
          crop_params.crop_fraction_top,
          crop_params.min_shape_ratio_after_crop
      );
      auto new_y1 = box.y1 + (box.height - new_height);
      result.y1 = new_y1;
      result.height = new_height;

    }

    if (crop_params.crop_fraction_bottom > 0) {
      new_height = calculate_new_height(
          new_height,
          box.width,
          crop_params.crop_fraction_bottom,
          crop_params.min_shape_ratio_after_crop
      );
      result.y2 = result.y1 + new_height;
      result.height = new_height;

    }
  }
  return result;
}

} // namespace nct

