//
// Created by mkuprowski on 06.05.22.
//
#pragma once
#include <nct_core/geometry/primitives.hpp>
#include <memory>

namespace nct::frames {

class AGeometryTransformer {
 public:
  AGeometryTransformer(const Resolution &original_res, const Resolution &target_res);
  virtual ~AGeometryTransformer() = default;

  const Resolution original_resolution;
  const Resolution target_resolution;
  [[nodiscard]] virtual AbsolutePoint to_original(const AbsolutePoint &point_in_target) const = 0;
  [[nodiscard]] virtual AbsoluteBox to_original(const AbsoluteBox &box_in_target) const;
  [[nodiscard]] virtual AbsolutePoint to_resized_space(const AbsolutePoint &point_in_original) const = 0;
  [[nodiscard]] virtual AbsoluteBox to_resized_space(const AbsoluteBox &box_to_transform_in_out) const;
};

class StraightforwardResizedGeometryTransformer : public AGeometryTransformer {
 public:
  explicit StraightforwardResizedGeometryTransformer(const Resolution &original_resolution,
                                                     const Resolution &target_resolution);

  [[nodiscard]] AbsolutePoint to_original(const AbsolutePoint &point_in_target) const override;
  [[nodiscard]] AbsolutePoint to_resized_space(const AbsolutePoint &point_in_original) const override;

 private:
  float x_scale_;
  float y_scale_;
};

class MaintainAspectRatioGeometryTransformer : public AGeometryTransformer {
 public:
  explicit MaintainAspectRatioGeometryTransformer(const Resolution &original_resolution,
                                                  const Resolution &target_resolution);

  [[nodiscard]] AbsolutePoint to_original(const AbsolutePoint &point_in_target) const override;
  [[nodiscard]] AbsolutePoint to_resized_space(const AbsolutePoint &point_in_original) const override;

 private:
  std::unique_ptr<StraightforwardResizedGeometryTransformer> straightforward_transformer;
  int x_padding_;
  int y_padding_;
};

class AspectRatioBottomRightPadGeometryTransformer : public AGeometryTransformer {
 public:
  explicit AspectRatioBottomRightPadGeometryTransformer(const Resolution &original_resolution,
                                                        const Resolution &target_resolution);
  [[nodiscard]] AbsolutePoint to_original(const AbsolutePoint &point_in_target) const override;
  [[nodiscard]] AbsolutePoint to_resized_space(const AbsolutePoint &point_in_original) const override;

 private:
  const float shape_min_ratio_;
};
}