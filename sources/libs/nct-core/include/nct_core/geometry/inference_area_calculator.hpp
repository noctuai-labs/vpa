#pragma once

#include "primitives.hpp"
#include <optional>

namespace nct {

class InferenceAreaCalculator {
 public:
  InferenceAreaCalculator();
  explicit InferenceAreaCalculator(const Resolution& resolution);

  AbsoluteBox get(const RelativeBox& roi, const Resolution& frame_resolution);
  void set_inference_area_resolution(const Resolution& resolution);

 private:
  void fit_x_coordinates(AbsolutePoint& top_left, AbsolutePoint& bottom_right, const Resolution& frame_resolution);
  void fit_y_coordinates(AbsolutePoint& top_left, AbsolutePoint& bottom_right, const Resolution& frame_resolution);

  std::optional<Resolution> inference_area_min_resolution_;
};

}