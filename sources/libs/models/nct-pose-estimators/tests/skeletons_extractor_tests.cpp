#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessing/skeletons_extractor.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml::pose {

class SkeletonExtractorTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(SkeletonExtractorTests, CheckPythonResultCorrectness) {
//  given:
  auto skeletons_extracor = SkeletonsExtractor();

  auto objects = Tensor3D<int>(1, 100, 18);
  objects.load(path_resolver_.resolve("postprocessing/objects.bin"));
  auto object_counts = Tensor1D<int>(1);
  object_counts.load(path_resolver_.resolve("postprocessing/object_counts.bin"));
  auto normalized_peaks = Tensor4D<float>(1, 18, 100, 2);
  normalized_peaks.load(path_resolver_.resolve("postprocessing/normalized_peaks.bin"));
  auto peak_confidences = Tensor3D<float>(1, 18, 100);
  peak_confidences.load(path_resolver_.resolve("postprocessing/peak_confidences.bin"));

  auto expected_skeletons = Tensor3D<float>(2, 18, 3);
  expected_skeletons.load(path_resolver_.resolve("postprocessing/extracted_skeletons.bin"));

//  when:
  auto skeletons_batch = skeletons_extracor.run(1, normalized_peaks, objects, object_counts, peak_confidences);

//  then:
  ASSERT_EQ(skeletons_batch.size(), 1);
  const auto& skeletons = skeletons_batch[0];

  ASSERT_EQ(skeletons.size(), 2);

  for (int skeleton_idx = 0; skeleton_idx < 2; skeleton_idx++) {
    for (int body_part = 0; body_part < 18; body_part++) {
      EXPECT_EQ(skeletons[skeleton_idx].points[body_part].coords.x, static_cast<int>(expected_skeletons[skeleton_idx][body_part][0] * 224));
      EXPECT_EQ(skeletons[skeleton_idx].points[body_part].coords.y, static_cast<int>(expected_skeletons[skeleton_idx][body_part][1] * 224));
      EXPECT_NEAR(skeletons[skeleton_idx].points[body_part].score, expected_skeletons[skeleton_idx][body_part][2], 0.0001);
    }
  }
}

}