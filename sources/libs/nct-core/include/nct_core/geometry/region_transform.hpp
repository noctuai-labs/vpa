#pragma once
#include "primitives.hpp"

namespace nct {

/**
 * An abstract class for a object that manages transformation between objects.
 *
 * An concrete implementation of this class should be able to make conversion of
 * geometry primitives between input space and a target space. This way we have
 * an abstraction layer on things like: straightforward transformation, transformations
 * with maintaining aspect ratio, or even it will suit with scenarios where we must
 * cut part of the frame and then move the points (i.e. from skeleton) into original frame
 * to pass it further to the metadata. This interface should fit nicely to all of this scenarios.
 */
class ARegionTransformation {
 public:
  explicit ARegionTransformation(Rect<float> &&input_region, Rect<float> &&target_region);
  virtual ~ARegionTransformation() = default;

  /**
   * The region of the input frame.
   * Note: This transformation not always must take whole frame.
   * The input region allows to have point of reference from where
   * the original frame piece came.
   */
  Rect<float> input_region;

  /**
   * This is the whole target area that is available to be filled.
   * Note: This does not always mean where actual frame will be put.
   * This will be true if for instance we would like to perform scaling
   * without changing aspect ratio, you will end up with paddings - the target region will
   * be i.e. Rect(0,0,224,224) but your frame will need to fill the rect like
   * (0, 20, 224, 204) [20px vertical padding]. - to get the region where frame will need to be filled please use
   * `get_target_transform_region` method.
   */
  Rect<float> target_region;

  /**
   * Transforms the point in the target space into a corresponding point in the original
   * frame coordinates
   *
   * @param point_in_target
   * @return
   */
  [[nodiscard]] virtual Point<float> from_target(const Point<float> &point_in_target) const = 0;

  /**
   * Transforms the rect in the target space into a corresponding rect in the original
   * frame coordinates
   *
   * @param rect_in_target
   * @return
   */
  [[nodiscard]] virtual Rect<float> from_target(const Rect<float> &rect_in_target) const = 0;

  /**
   * Returns the area in the target frame where resized content of original frame will be placed.
   */
  [[nodiscard]] virtual Rect<float> get_target_transform_region() const = 0;
};

/*
 * The region transformation that fits the input frame into target frame
 * it does not care about aspect ratios.
 *
 * This class allows you to simply resize frame (or a part of it) into target region.
 */
class StraightforwardRegionTransformation : public ARegionTransformation {
 public:
  /**
   * @param input_region The ROI in the coordinate space of the input frame. Most likely
   * you would like to use the pixel cordianes. i.e. you will put ROI of 0,0,1920,1080
   * in scale the full frame. You are able to select the frame region that suits your needs.
   * @param target_region The ROI of the target frame -
   */
  explicit StraightforwardRegionTransformation(Rect<float> &&input_region, Rect<float> &&target_region);

  [[nodiscard]] Point<float> from_target(const Point<float> &point_in_target) const override;
  [[nodiscard]] Rect<float> from_target(const Rect<float> &rect_in_target) const override;
  [[nodiscard]] Rect<float> get_target_transform_region() const override;
 private:
  float x_ratio = 1.0f;
  float y_ratio = 1.0f;
};
}