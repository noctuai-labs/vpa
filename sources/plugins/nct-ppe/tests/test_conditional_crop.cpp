#include <gtest/gtest.h>

#include <nct_core/geometry/primitives.hpp>

#include "tools/conditional_crop.hpp"

using namespace nct;

TEST(TestConditionalCrop, shouldCropBottomLikePython) {
  auto original_box = AbsoluteBox(0, 0, 120, 350); // 350 -> 245
  auto crop_params = ConditionalCropParameters{
      2, 0, 0, 0.3
  };

  auto cropped_box = conditional_crop(original_box, crop_params);

  EXPECT_EQ(cropped_box.x1, original_box.x1);
  EXPECT_EQ(cropped_box.y1, original_box.y1);
  EXPECT_EQ(cropped_box.x2, original_box.x2);
  EXPECT_EQ(cropped_box.y2, 245);
  EXPECT_EQ(cropped_box.height, 245);
  EXPECT_EQ(cropped_box.height, 245);
  EXPECT_EQ(cropped_box.width, original_box.width);
}

TEST(TestConditionalCrop, shouldCropTopLikePython) {
  auto original_box = AbsoluteBox(0, 0, 320, 530); // 530 -> 371
  auto crop_params = ConditionalCropParameters{1.5, 0, 0.3, 0};

  auto cropped_box = conditional_crop(original_box, crop_params);

  EXPECT_EQ(cropped_box.x1, original_box.x1);
  EXPECT_EQ(cropped_box.y1, 159); // 530 height -> 371 height; New y1 = 530 - 371 -> 159 (we shrink top, not bottom).
  EXPECT_EQ(cropped_box.x2, original_box.x2);
  EXPECT_EQ(cropped_box.y2, original_box.y2);
  EXPECT_EQ(cropped_box.width, original_box.width);
  EXPECT_EQ(cropped_box.height, 371);
}

TEST(TestConditionalCrop, shouldCropTopAndBottomLikePython) {
  auto original_box = AbsoluteBox(0, 0, 224, 640);
  auto crop_params = ConditionalCropParameters{1.5, 0, 0.2, 0.3};

  auto cropped_box = conditional_crop(original_box, crop_params);

  EXPECT_EQ(cropped_box.x1, original_box.x1);
  EXPECT_EQ(cropped_box.y1, 128);
  EXPECT_EQ(cropped_box.x2, original_box.x2);
  EXPECT_EQ(cropped_box.y2, 486);  // 128 + 358 (new_y1 + final_height)
  EXPECT_EQ(cropped_box.width, original_box.width);
  EXPECT_EQ(cropped_box.height, 358);
}

TEST(TestConditionalCrop, shouldRestrictCroppedMinShapeRatioLikePython) {
  auto original_box = AbsoluteBox(0, 0, 224, 640);
  auto crop_params = ConditionalCropParameters{1.5, 2.0, 0.0, 0.4};

  auto cropped_box = conditional_crop(original_box, crop_params);

  EXPECT_EQ(cropped_box.x1, original_box.x1);
  EXPECT_EQ(cropped_box.y1, original_box.y1);
  EXPECT_EQ(cropped_box.x2, original_box.x2);
  EXPECT_EQ(cropped_box.y2, 448);
  EXPECT_EQ(cropped_box.width, original_box.width);
  EXPECT_EQ(cropped_box.height, 448);
}

TEST(TestConditionalCrop, shouldCropNonZeroStartingPointLikePython) {
  auto original_box = AbsoluteBox(220, 140, 480, 640);
  auto crop_params = ConditionalCropParameters{1.5, 0.0, 0.3, 0.4};

  auto cropped_box = conditional_crop(original_box, crop_params);

// expected box:
  EXPECT_EQ(cropped_box.x1, original_box.x1);
  EXPECT_EQ(cropped_box.y1, 290);
  EXPECT_EQ(cropped_box.x2, original_box.x2);
  EXPECT_EQ(cropped_box.y2, 500);
  EXPECT_EQ(cropped_box.width, original_box.width);
  EXPECT_EQ(cropped_box.height, 210);

}