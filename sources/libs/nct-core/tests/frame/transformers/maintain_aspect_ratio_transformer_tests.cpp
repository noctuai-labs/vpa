#include <gtest/gtest.h>
#include <nct_core/frames/transformers/coord_transformers.hpp>

namespace nct::frames {

struct TestParams {
  Resolution original_res;
  Resolution target_res;
};

struct PointTestParams : public TestParams {
  AbsolutePoint point;
  AbsolutePoint expected_original_point;
};

struct RectTestParams : public TestParams {
  AbsoluteBox box;
  AbsoluteBox expected_original_box;
};

class MaintainAspectRatioGeometryTransformPointTests : public ::testing::TestWithParam<PointTestParams> {

};

TEST_P(MaintainAspectRatioGeometryTransformPointTests, CheckPointMaintainAspectRatioPointCalculation) {
//  given:
  auto test_params = GetParam();
  auto transformer =
      std::make_unique<MaintainAspectRatioGeometryTransformer>(test_params.original_res, test_params.target_res);

//  when:
  auto result_point = transformer->to_original(test_params.point);

//  then:
  EXPECT_EQ(result_point, test_params.expected_original_point);
}

INSTANTIATE_TEST_SUITE_P(
    MaintainAspectRatioGeometryTransformers,
    MaintainAspectRatioGeometryTransformPointTests,
    ::testing::Values(
        PointTestParams{
            Resolution(810, 1080),
            Resolution(256, 320),
            AbsolutePoint(23, 116),
            AbsolutePoint(51, 392)
        },
        PointTestParams{
            Resolution(810, 1080),
            Resolution(256, 320),
            AbsolutePoint(80, 267),
            AbsolutePoint(243, 901)
        },
        PointTestParams{
            Resolution(1280, 720),
            Resolution(256, 160),
            AbsolutePoint(147, 15),
            AbsolutePoint(735, 35)
        },
        PointTestParams{
            Resolution(1280, 720),
            Resolution(256, 160),
            AbsolutePoint(231, 151),
            AbsolutePoint(1155, 715)
        }
    )
);

class MaintainAspectRatioGeometryTransformRectTests : public ::testing::TestWithParam<RectTestParams> {

};

TEST_P(MaintainAspectRatioGeometryTransformRectTests, CheckPointMaintainAspectRatioRectCalculation) {
//  given:
  auto test_params = GetParam();
  std::unique_ptr<AGeometryTransformer> transformer =
      std::make_unique<MaintainAspectRatioGeometryTransformer>(test_params.original_res, test_params.target_res);

//  when:
  auto result_box = transformer->to_original(test_params.box);

//  then:
  EXPECT_EQ(result_box, test_params.expected_original_box);
}

INSTANTIATE_TEST_SUITE_P(
    MaintainAspectRatioGeometryTransformRectTests,
    MaintainAspectRatioGeometryTransformRectTests,
    ::testing::Values(
        RectTestParams{
            Resolution(810, 1080),
            Resolution(256, 320),
            AbsoluteBox(23, 116, 80, 267),
            AbsoluteBox(51, 392, 243, 901)
        },
        RectTestParams{
            Resolution(810, 1080),
            Resolution(256, 320),
            AbsoluteBox(209, 105, 249, 258),
            AbsoluteBox(678, 354, 810, 871)
        },
        RectTestParams{
            Resolution(1280, 720),
            Resolution(256, 160),
            AbsoluteBox(147, 15, 231, 151),
            AbsoluteBox(735, 35, 1155, 715)
        },
        RectTestParams{
            Resolution(1280, 720),
            Resolution(256, 160),
            AbsoluteBox(195, 70, 206, 92),
            AbsoluteBox(975, 310, 1030, 420)
        }
    )
);
}