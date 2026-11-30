#include "nct_firesmoke_classifers/efficientnet_b1/cams_model_runner.hpp"
#include <nct_firesmoke_classifers/model_factories.hpp>
#include "nct_settings/analytics/model.hpp"
#include "nct_core/tests/assets.hpp"
#include "nct_opencv/frames/frames.hpp"
#include <gtest/gtest.h>

namespace nct::ml::firesmoke {

using nct::frames::opencv::BatchedFrames;
using nct::frames::opencv::Frame;

class FireSmokeCAMSModelRunnerTestParametrized : public ::testing::TestWithParam<std::pair<int, int>> {};

TEST_P(FireSmokeCAMSModelRunnerTestParametrized, shouldCorrectlyEstimateCAMSize) {
//  given
  auto param = GetParam();
  auto frame_size = param.first;
  auto expected_cam_size = param.second;

//  when
  auto cam_size = CAMSModelRunner::infer_cam_size(frame_size);

//  then
  EXPECT_EQ(expected_cam_size, cam_size);

}

INSTANTIATE_TEST_SUITE_P(
    EstimateCAMSizeFromResolutionTests, FireSmokeCAMSModelRunnerTestParametrized,
    ::testing::Values(
        std::make_pair(160, 5),
        std::make_pair(224, 7),
        std::make_pair(240, 8),
        std::make_pair(260, 9),
        std::make_pair(280, 9),
        std::make_pair(300, 10),
        std::make_pair(384, 12)
    )
);

}