#include <gtest/gtest.h>
#include "nct_opencv/frames/frames.hpp"
#include "nct_ppe_classifiers/model_runner_factory.hpp"
#include "nct_core/utils/gpu_parameters.hpp"
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

using nct::frames::opencv::BatchedFrames;
using nct::frames::opencv::Frame;

class PPEModelRunnerTests : public ::testing::Test {
 public:
 protected:
  CUDAParameters cuda_parameters_;
  nct::test::AssetPathResolver path_resolver_;
};

TEST_F(PPEModelRunnerTests, shouldDetectHatAndVest) {
  // given
  auto model_runner = PPEClassifierModelFactory::create(cuda_parameters_);
  auto batched_frames = BatchedFrames( // mock batch of three
      {
          Frame(path_resolver_.resolve("hat_and_coat_present.jpg"),"test_stream"),
          Frame(path_resolver_.resolve("hat_and_coat_present.jpg"),"test_stream"),
          Frame(path_resolver_.resolve("hat_and_coat_present.jpg"),"test_stream")
      }
  );

  // when
  auto scores = model_runner->classify(batched_frames);

  // then
  EXPECT_EQ(scores.size(), 3);

  for (auto score : scores) {
    // Python results 0.95234966, 0.8697661 - WARNING: these are values without Conditional Crop.
    EXPECT_NEAR(score.hat_equipped_probability, 0.95234966, 0.015f);
    EXPECT_NEAR(score.vest_equipped_probability, 0.8697661, 0.015f);
  }

}

}

