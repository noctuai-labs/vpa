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

class StraightforwardGeometryTransformPointTests : public ::testing::TestWithParam<PointTestParams> {

};

TEST_P(StraightforwardGeometryTransformPointTests, CheckPointStraightForwardPointCalculation) {
//  given:
  auto test_params = GetParam();
  auto transformer =
      std::make_unique<StraightforwardResizedGeometryTransformer>(test_params.original_res, test_params.target_res);

//  when:
  auto result_point = transformer->to_original(test_params.point);

//  then:
  EXPECT_EQ(result_point, test_params.expected_original_point);
}

INSTANTIATE_TEST_SUITE_P(
    StraightforwardGeometryTransformers,
    StraightforwardGeometryTransformPointTests,
    ::testing::Values(
        PointTestParams{
            Resolution(100, 100),
            Resolution(10, 10),
            AbsolutePoint(3, 3),
            AbsolutePoint(30, 30)
        },
        PointTestParams{
            Resolution(100, 100),
            Resolution(10, 10),
            AbsolutePoint(0, 0),
            AbsolutePoint(0, 0)
        },
        PointTestParams{
            Resolution(100, 100),
            Resolution(10, 10),
            AbsolutePoint(10, 10),
            AbsolutePoint(100, 100)
        },
        PointTestParams{
            Resolution(10, 10),
            Resolution(10, 10),
            AbsolutePoint(6, 4),
            AbsolutePoint(6, 4)
        },
        PointTestParams{
            Resolution(10, 10),
            Resolution(100, 100),
            AbsolutePoint(34, 39),
            AbsolutePoint(3, 4)
        }
    )
);

class StraightforwardGeometryTransformRectTests : public ::testing::TestWithParam<RectTestParams> {

};

TEST_P(StraightforwardGeometryTransformRectTests, CheckPointStraightForwardRectCalculation) {
//  given:
  auto test_params = GetParam();
  std::unique_ptr<AGeometryTransformer> transformer =
      std::make_unique<StraightforwardResizedGeometryTransformer>(test_params.original_res, test_params.target_res);

//  when:
  auto result_box = transformer->to_original(test_params.box);

//  then:
  EXPECT_EQ(result_box, test_params.expected_original_box);
}

INSTANTIATE_TEST_SUITE_P(
    StraightforwardGeometryTransformRectTests,
    StraightforwardGeometryTransformRectTests,
    ::testing::Values(
        RectTestParams{
            Resolution(100, 100),
            Resolution(10, 10),
            AbsoluteBox(3, 3, 4, 4),
            AbsoluteBox(30, 30, 40, 40)
        },
        RectTestParams{
            Resolution(100, 100),
            Resolution(10, 10),
            AbsoluteBox(0, 0, 10, 10),
            AbsoluteBox(0, 0, 100, 100)
        },
        RectTestParams{
            Resolution(10, 10),
            Resolution(10, 10),
            AbsoluteBox(1, 2, 3, 4),
            AbsoluteBox(1, 2, 3, 4)
        },
        RectTestParams{
            Resolution(10, 10),
            Resolution(100, 100),
            AbsoluteBox(AbsolutePoint(34, 39), AbsolutePoint(88, 51)),
            AbsoluteBox(AbsolutePoint(3, 4), AbsolutePoint(9, 5))
        }
    )
);
}