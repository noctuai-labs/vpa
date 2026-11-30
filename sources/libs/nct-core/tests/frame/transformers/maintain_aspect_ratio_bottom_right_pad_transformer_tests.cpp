#include <gtest/gtest.h>
#include <nct_core/frames/transformers/coord_transformers.hpp>

namespace nct::frames::opencv {

struct TestParams {
    AbsoluteBox input_box;
    AbsoluteBox expected_output_box;
};

class MaintainAspectRatioBottomRightPadTransformerTest : public ::testing::TestWithParam<TestParams> {
};

TEST_P(MaintainAspectRatioBottomRightPadTransformerTest, shouldCorrectlyRescaleBox) {
    auto original_resolution = Resolution(768, 576);
    auto target_resolution = Resolution(608, 352);
    auto transformer = AspectRatioBottomRightPadGeometryTransformer(original_resolution, target_resolution);

    auto test_params = GetParam();

    auto rescaled_box = AbsoluteBox (
            transformer.to_original(test_params.input_box.top_left),
            transformer.to_original(test_params.input_box.bottom_right)
    );


    EXPECT_EQ(rescaled_box, test_params.expected_output_box);

};

INSTANTIATE_TEST_SUITE_P(
        MaintainAspectRatioBottomRightPadTransformer,
        MaintainAspectRatioBottomRightPadTransformerTest,
        ::testing::Values(
                TestParams{
                        AbsoluteBox(74, 75,  345, 254),
                        AbsoluteBox(121, 123, 565, 416)
                },
                TestParams{
                        AbsoluteBox(80, 136,190, 329),
                        AbsoluteBox(131, 223, 311, 538)
                },
                TestParams{
                        AbsoluteBox(283, 48,424, 104),
                        AbsoluteBox(463, 79, 694, 170)
                },
                TestParams{
                        AbsoluteBox(35, 44, 69, 79),
                        AbsoluteBox(57, 72, 113, 129)
                },
                TestParams{
                        AbsoluteBox(84, 87, 160, 131),
                        AbsoluteBox(137, 142, 262, 214)
                },
                // Test box coordinates clipping case.
                TestParams{
                        AbsoluteBox(-1, -1, 1000, 1000),
                        AbsoluteBox(0, 0, 768, 576)
                }
        )
);

}