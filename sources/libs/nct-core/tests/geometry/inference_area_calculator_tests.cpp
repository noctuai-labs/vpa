#include <gtest/gtest.h>
#include <nct_core/geometry/inference_area_calculator.hpp>
#include <nct_core/exceptions.hpp>

namespace nct {

namespace {
const Resolution test_inference_area_resolution{200, 100};

struct TestParameters {
  RelativeBox roi{};
  AbsoluteBox expected_area{};
  Resolution frame_resolution{1000, 1000};
};

const TestParameters roi_both_dimensions_enough{RelativeBox{RelativePoint(0.2f, 0.35f), RelativePoint(0.8f, 0.65f)},
                                                AbsoluteBox{AbsolutePoint(200, 350), AbsolutePoint(800, 650)}};
const TestParameters roi_both_dimensions_too_small_fitted{
    RelativeBox{RelativePoint(0.45f, 0.48f), RelativePoint(0.55f, 0.52f)},
    AbsoluteBox{AbsolutePoint(400, 450), AbsolutePoint(600, 550)}};
const TestParameters roi_width_too_small_fitted{RelativeBox{RelativePoint(0.45f, 0.35f), RelativePoint(0.55f, 0.65f)},
                                                AbsoluteBox{AbsolutePoint(400, 350), AbsolutePoint(600, 650)}};
const TestParameters roi_height_too_small_fitted{RelativeBox{RelativePoint(0.2f, 0.48f), RelativePoint(0.8f, 0.52f)},
                                                 AbsoluteBox{AbsolutePoint(200, 450), AbsolutePoint(800, 550)}};
const TestParameters roi_width_too_small_and_not_fitted_left{
    RelativeBox{RelativePoint(0.95f, 0.35f), RelativePoint(0.95f, 0.65f)},
    AbsoluteBox{AbsolutePoint(800, 350), AbsolutePoint(1000, 650)}};
const TestParameters roi_width_too_small_and_not_fitted_right{
    RelativeBox{RelativePoint(0.05f, 0.35f), RelativePoint(0.10f, 0.65f)},
    AbsoluteBox{AbsolutePoint(0, 350), AbsolutePoint(200, 650)}};
const TestParameters roi_height_too_small_and_not_fitted_top{
    RelativeBox{RelativePoint(0.2f, 0.01f), RelativePoint(0.8f, 0.03f)},
    AbsoluteBox{AbsolutePoint(200, 0), AbsolutePoint(800, 100)}};
const TestParameters roi_height_too_small_and_not_fitted_bottom{
    RelativeBox{RelativePoint(0.2f, 0.97f), RelativePoint(0.8f, 0.99f)},
    AbsoluteBox{AbsolutePoint(200, 900), AbsolutePoint(800, 1000)}};
const TestParameters roi_both_dimensions_too_small_not_fitted_top_left{
    RelativeBox{RelativePoint(0.05f, 0.01f), RelativePoint(0.10f, 0.03f)},
    AbsoluteBox{AbsolutePoint(0, 0), AbsolutePoint(200, 100)}};
const TestParameters roi_both_dimensions_too_small_not_fitted_top_right{
    RelativeBox{RelativePoint(0.90f, 0.01f), RelativePoint(0.95f, 0.03f)},
    AbsoluteBox{AbsolutePoint(800, 0), AbsolutePoint(1000, 100)}};
const TestParameters roi_both_dimensions_too_small_not_fitted_bottom_left{
    RelativeBox{RelativePoint(0.05f, 0.97f), RelativePoint(0.10f, 0.99f)},
    AbsoluteBox{AbsolutePoint(0, 900), AbsolutePoint(200, 1000)}};
const TestParameters roi_both_dimensions_too_small_not_fitted_bottom_right{
    RelativeBox{RelativePoint(0.90f, 0.97f), RelativePoint(0.95f, 0.99f)},
    AbsoluteBox{AbsolutePoint(800, 900), AbsolutePoint(1000, 1000)}};
}

class InferenceAreaCalculatorTest : public ::testing::TestWithParam<TestParameters> {
 protected:
  InferenceAreaCalculator unit_{test_inference_area_resolution};
};

TEST_P(InferenceAreaCalculatorTest, CheckCalculatedInferenceArea) {
  const RelativeBox& roi = GetParam().roi;
  const Resolution& frame_resolution = GetParam().frame_resolution;
  const AbsoluteBox roi_absolute = roi * frame_resolution;

  const auto result = unit_.get(roi, frame_resolution);

  EXPECT_EQ(result, GetParam().expected_area);
  EXPECT_TRUE(result.is_inside(roi_absolute.top_left));
  EXPECT_TRUE(result.is_inside(roi_absolute.bottom_right));
}

INSTANTIATE_TEST_SUITE_P(TestFittedRoi, InferenceAreaCalculatorTest,
                         ::testing::Values(roi_both_dimensions_enough, roi_both_dimensions_too_small_fitted,
                                           roi_width_too_small_fitted, roi_height_too_small_fitted));

INSTANTIATE_TEST_SUITE_P(TestNotFittedRoi, InferenceAreaCalculatorTest,
                         ::testing::Values(roi_width_too_small_and_not_fitted_left,
                                           roi_width_too_small_and_not_fitted_right,
                                           roi_height_too_small_and_not_fitted_top,
                                           roi_height_too_small_and_not_fitted_bottom,
                                           roi_both_dimensions_too_small_not_fitted_top_left,
                                           roi_both_dimensions_too_small_not_fitted_top_right,
                                           roi_both_dimensions_too_small_not_fitted_bottom_left,
                                           roi_both_dimensions_too_small_not_fitted_bottom_right));

class InferenceAreaCalculatorExceptionTest : public ::testing::Test {
 protected:
  InferenceAreaCalculator unit_{};
  const RelativeBox roi_{RelativePoint(0.2f, 0.35f), RelativePoint(0.8f, 0.65f)};
  const Resolution frame_resolution_{1000, 1000};
};

TEST_F(InferenceAreaCalculatorExceptionTest, ExpectExceptionWhenNoResolutionSet) {
  EXPECT_THROW(unit_.get(roi_, frame_resolution_), NoctuaiError);
}

TEST_F(InferenceAreaCalculatorExceptionTest, ExpectNoExceptionWhenResolutionSet) {
  const Resolution inference_resolution_{200, 200};

  unit_.set_inference_area_resolution(inference_resolution_);

  EXPECT_NO_THROW(unit_.get(roi_, frame_resolution_));
}

}