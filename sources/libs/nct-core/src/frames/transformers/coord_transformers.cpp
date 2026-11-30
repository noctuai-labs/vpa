#include "nct_core/frames/transformers/coord_transformers.hpp"
#include <nct_core/exceptions.hpp>
#include <cmath>

namespace nct::frames {

AGeometryTransformer::AGeometryTransformer(const Resolution &original_res, const Resolution &target_res)
    : original_resolution(original_res), target_resolution(target_res) {}

AbsoluteBox AGeometryTransformer::to_original(const AbsoluteBox &box_in_target) const {
  return AbsoluteBox(to_original(box_in_target.top_left), to_original(box_in_target.bottom_right));
}

AbsoluteBox AGeometryTransformer::to_resized_space(const AbsoluteBox &box_to_transform_in_out) const {
  return AbsoluteBox(to_resized_space(box_to_transform_in_out.top_left),
                     to_resized_space(box_to_transform_in_out.bottom_right));
}

AbsolutePoint MaintainAspectRatioGeometryTransformer::to_resized_space(const AbsolutePoint &point_in_original) const {
  throw NotImplementedError("No aspect ration back to resized space tranformer yet!");
}

StraightforwardResizedGeometryTransformer::StraightforwardResizedGeometryTransformer(
    const Resolution &original_resolution, const Resolution &target_resolution)
    : AGeometryTransformer(original_resolution, target_resolution) {
  if (target_resolution.width == 0 || target_resolution.height == 0) {
    throw InvalidArgument("Target resolution cannot be 0");
  }

  x_scale_ = static_cast<float>(original_resolution.width) / target_resolution.width;
  y_scale_ = static_cast<float>(original_resolution.height) / target_resolution.height;
}

AbsolutePoint StraightforwardResizedGeometryTransformer::to_original(const AbsolutePoint &point_in_target) const {
  return AbsolutePoint(
      std::min(std::max(0, static_cast<int>(std::round(point_in_target.x * x_scale_))), original_resolution.width),
      std::min(std::max(0, static_cast<int>(std::round(point_in_target.y * y_scale_))), original_resolution.height));
}

AbsolutePoint StraightforwardResizedGeometryTransformer::to_resized_space(
    const AbsolutePoint &point_in_original) const {
  return AbsolutePoint(
      std::min(std::max(0, static_cast<int>(std::round(point_in_original.x / x_scale_))), original_resolution.width),
      std::min(std::max(0, static_cast<int>(std::round(point_in_original.y / y_scale_))), original_resolution.height));
}

MaintainAspectRatioGeometryTransformer::MaintainAspectRatioGeometryTransformer(const Resolution &original_res,
                                                                               const Resolution &target_res)
    : AGeometryTransformer(original_res, target_res) {
  enum class Mode { HORIZONTAL, VERTICAL };

  auto horizontal_gain = static_cast<float>(original_resolution.width) / target_resolution.width;
  auto vertical_gain = static_cast<float>(original_resolution.height) / target_resolution.height;

  auto mode = (horizontal_gain > vertical_gain) ? Mode::HORIZONTAL : Mode::VERTICAL;

  float gain;
  int placement_width;
  int placement_height;
  switch (mode) {
    case Mode::HORIZONTAL: {
      gain = horizontal_gain;
      placement_width = static_cast<int>(original_resolution.width / gain);
      placement_height = static_cast<int>(original_resolution.height / gain);
      x_padding_ = 0;
      y_padding_ = (target_resolution.height - placement_height) / 2;
      break;
    }

    case Mode::VERTICAL: {
      gain = vertical_gain;
      placement_width = static_cast<int>(original_resolution.width / gain);
      placement_height = static_cast<int>(original_resolution.height / gain);
      x_padding_ = (target_resolution.width - placement_width) / 2;
      y_padding_ = 0;
      break;
    }
  }

  straightforward_transformer = std::make_unique<StraightforwardResizedGeometryTransformer>(
      original_resolution, Resolution(placement_width, placement_height));
}

AbsolutePoint MaintainAspectRatioGeometryTransformer::to_original(const AbsolutePoint &point_in_target) const {
  return straightforward_transformer->to_original(
      AbsolutePoint(point_in_target.x - x_padding_, point_in_target.y - y_padding_));
}

AspectRatioBottomRightPadGeometryTransformer::AspectRatioBottomRightPadGeometryTransformer(
    const Resolution &original_res, const Resolution &target_res)
    : AGeometryTransformer(original_res, target_res),
      shape_min_ratio_(
          std::min(static_cast<float>(target_resolution.height) / static_cast<float>(original_resolution.height),
                   static_cast<float>(target_resolution.width) / static_cast<float>(original_resolution.width))) {}

AbsolutePoint AspectRatioBottomRightPadGeometryTransformer::to_original(const AbsolutePoint &point_in_target) const {
  const auto new_x = std::round(static_cast<float>(point_in_target.x) / shape_min_ratio_);
  const auto new_y = std::round(static_cast<float>(point_in_target.y) / shape_min_ratio_);
  return AbsolutePoint(std::min(std::max(static_cast<int>(new_x), 0), original_resolution.width),
                       std::min(std::max(static_cast<int>(new_y), 0), original_resolution.height));
}

AbsolutePoint AspectRatioBottomRightPadGeometryTransformer::to_resized_space(
    const AbsolutePoint &point_in_original) const {
  return AbsolutePoint(std::round(point_in_original.x * shape_min_ratio_),
                       std::round(point_in_original.y * shape_min_ratio_));
}

}