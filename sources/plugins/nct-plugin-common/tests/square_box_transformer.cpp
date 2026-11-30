#include <gtest/gtest.h>
#include <nct_plugin_common/tools/square_box_transformer.hpp>

using namespace nct;

constexpr float tolerance = 1e-3;

class TestParams {
 public:
  explicit TestParams(const RelativeBox &input_,
                      const AbsoluteBox &expected_,
                      const Resolution &resolution_ = Resolution(1920, 1080)) :
      input(input_ * resolution_),
      expected(expected_),
      resolution(resolution_) {

  }

  AbsoluteBox input;
  AbsoluteBox expected;
  Resolution resolution;
};

class SquareBoxTransformerTests : public ::testing::TestWithParam<TestParams> {

};

TEST_P(SquareBoxTransformerTests, CheckIfOutputMatches) {
  // given:
  auto &params = GetParam();

  // when:
  auto result_box = to_square_box(params.input, params.resolution);

  // then:
  EXPECT_EQ(result_box, params.expected);
}

INSTANTIATE_TEST_SUITE_P
(
    SquareBoxTransformerTests,
    SquareBoxTransformerTests,
    ::testing::Values(
        TestParams(               //HorizontalRectangle
            RelativeBox(0.1f, 0.1f, 0.3f, 0.4f),
            AbsoluteBox(192, 78, 576, 462)
        ), TestParams(            //VerticalRectangle
            RelativeBox(0.4f, 0.3f, 0.8f, 0.5f),
            AbsoluteBox(768, 48, 1536, 816)
        ), TestParams(            //InputAlreadySquared
            RelativeBox(0.1f, 0.1f, 0.2f, 0.2f),
            AbsoluteBox(192, 66, 384, 258)
        ), TestParams(            //OutputTopIsBelowZero
            RelativeBox(0.1f, 0.1f, 0.6f, 0.4f),
            AbsoluteBox(192, 0, 1152, 960)
        ), TestParams(            //OutputLeftIsBelowZero
            RelativeBox(0.1f, 0.1f, 0.2f, 0.7f),
            AbsoluteBox(0, 108, 648, 756)
        ), TestParams(            //OutputBottomIsLargerThanFrameHeight
            RelativeBox(0.1f, 0.8f, 0.4f, 1.f),
            AbsoluteBox(192, 504, 768, 1080)
        ), TestParams(            //OutputRightIsLargerThanFrameWidth
            RelativeBox(0.75f, 0.1f, 0.9f, 0.85f),
            AbsoluteBox(1110, 108, 1920, 918)
        ), TestParams(            //SquareEdgeBeingClippedByFrameWidth
            RelativeBox(0.01f, 0.05f, 0.92f, 0.5f),
            AbsoluteBox(352, 0, 1432, 1080)
        )
    )
);
