#include "nct_core/geometry/inference_area_calculator.hpp"
#include "nct_core/exceptions.hpp"

namespace nct {

InferenceAreaCalculator::InferenceAreaCalculator() : inference_area_min_resolution_{std::nullopt} {}

InferenceAreaCalculator::InferenceAreaCalculator(const Resolution& resolution)
    : inference_area_min_resolution_{resolution} {}

AbsoluteBox InferenceAreaCalculator::get(const RelativeBox& roi, const Resolution& frame_resolution) {
  if (!inference_area_min_resolution_.has_value()) {
    throw NoctuaiError("InferenceAreaCalculator used but no inference area resolution set");
  }

  if (inference_area_min_resolution_->is_inside(frame_resolution)) {
    return AbsoluteBox(Point(0, 0), frame_resolution.width, frame_resolution.height);
  }

  const AbsoluteBox absolute_roi = roi * frame_resolution;

  if (absolute_roi.width >= inference_area_min_resolution_->width &&
      absolute_roi.height >= inference_area_min_resolution_->height) {
    return absolute_roi;
  }

  const AbsolutePoint roi_center_point = absolute_roi.get_center_point();
  AbsolutePoint inference_top_left{};
  AbsolutePoint inference_bottom_right{};

  if (absolute_roi.width < inference_area_min_resolution_->width &&
      absolute_roi.height < inference_area_min_resolution_->height) {
    inference_top_left = AbsolutePoint(roi_center_point.x - inference_area_min_resolution_->width / 2,
                                       roi_center_point.y - inference_area_min_resolution_->height / 2);
    inference_bottom_right = AbsolutePoint(inference_top_left.x + inference_area_min_resolution_->width,
                                           inference_top_left.y + inference_area_min_resolution_->height);

    fit_x_coordinates(inference_top_left, inference_bottom_right, frame_resolution);
    fit_y_coordinates(inference_top_left, inference_bottom_right, frame_resolution);

  } else if (absolute_roi.width >= inference_area_min_resolution_->width &&
             absolute_roi.height < inference_area_min_resolution_->height) {
    inference_top_left =
        AbsolutePoint(absolute_roi.top_left.x, roi_center_point.y - inference_area_min_resolution_->height / 2);
    inference_bottom_right =
        AbsolutePoint(absolute_roi.bottom_right.x, inference_top_left.y + inference_area_min_resolution_->height);

    fit_y_coordinates(inference_top_left, inference_bottom_right, frame_resolution);

  } else if (absolute_roi.width < inference_area_min_resolution_->width &&
             absolute_roi.height >= inference_area_min_resolution_->height) {
    inference_top_left =
        AbsolutePoint(roi_center_point.x - inference_area_min_resolution_->width / 2, absolute_roi.top_left.y);
    inference_bottom_right =
        AbsolutePoint(inference_top_left.x + inference_area_min_resolution_->width, absolute_roi.bottom_right.y);

    fit_x_coordinates(inference_top_left, inference_bottom_right, frame_resolution);
  } else {
    throw NoctuaiError("Unhandled case in InferenceAreaCalculator::get()");
  }

  return AbsoluteBox(inference_top_left, inference_bottom_right);
}

void InferenceAreaCalculator::set_inference_area_resolution(const Resolution& resolution) {
  inference_area_min_resolution_ = resolution;
}

void InferenceAreaCalculator::fit_x_coordinates(AbsolutePoint& top_left, AbsolutePoint& bottom_right,
                                                const Resolution& frame_resolution) {
  if (top_left.x < 0) {
    bottom_right.x -= top_left.x;
    top_left.x = 0;
  } else if (bottom_right.x > frame_resolution.width) {
    const int offset = bottom_right.x - frame_resolution.width;
    bottom_right.x = frame_resolution.width;
    top_left.x -= offset;
  }
}
void InferenceAreaCalculator::fit_y_coordinates(AbsolutePoint& top_left, AbsolutePoint& bottom_right,
                                                const Resolution& frame_resolution) {
  if (top_left.y < 0) {
    bottom_right.y -= top_left.y;
    top_left.y = 0;
  } else if (bottom_right.y > frame_resolution.height) {
    const int offset = bottom_right.y - frame_resolution.height;
    bottom_right.y = frame_resolution.height;
    top_left.y -= offset;
  }
}

}
