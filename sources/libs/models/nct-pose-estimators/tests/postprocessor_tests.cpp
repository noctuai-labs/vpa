#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessor.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml::pose {

class PostprocessorTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(PostprocessorTests, CheckPythonResultCorrectness) {
//  given:
  auto postprocessor = TRTPosePostprocessor(5);

  auto cmap = Tensor4D<float>(1, 18, 56, 56);
  cmap.load(path_resolver_.resolve("postprocessing/cmap.bin"));

  auto paf = Tensor4D<float>(1, 42, 56, 56);
  paf.load(path_resolver_.resolve("postprocessing/paf.bin"));

  auto expected_skeletons = Tensor3D<float>(2, 18, 3);
  expected_skeletons.load(path_resolver_.resolve("postprocessing/extracted_skeletons.bin"));

//  when:
  auto postprocessing_params = std::vector<PostprocessingParams>({
                                                                     PostprocessingParams{
                                                                         1.0f, 3}
                                                                 });
  auto skeletons_batch = postprocessor.run(1, cmap, paf, postprocessing_params);


//  then:
  ASSERT_EQ(skeletons_batch.size(), 1);
  const auto &skeletons = skeletons_batch[0];

  ASSERT_EQ(skeletons.size(), 2);

  for (int skeleton_idx = 0; skeleton_idx < 2; skeleton_idx++) {
    for (int body_part = 0; body_part < 18; body_part++) {
      EXPECT_EQ(skeletons[skeleton_idx].points[body_part].coords.x,
                static_cast<int>(expected_skeletons[skeleton_idx][body_part][0] * 224));
      EXPECT_EQ(skeletons[skeleton_idx].points[body_part].coords.y,
                static_cast<int>(expected_skeletons[skeleton_idx][body_part][1] * 224));
      EXPECT_NEAR(skeletons[skeleton_idx].points[body_part].score,
                  expected_skeletons[skeleton_idx][body_part][2],
                  0.0001);
    }
  }
}

}