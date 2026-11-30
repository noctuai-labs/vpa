#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessing/peak_refiner.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml::pose {

class PeakRefinerTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(PeakRefinerTests, CheckPythonResultCorrectness) {
//  given:
  auto peak_finder = PeakRefiner();

  auto cmap = Tensor4D<float>(1, 18, 56, 56);
  cmap.load(path_resolver_.resolve("postprocessing/cmap.bin"));
  auto counts = Tensor2D<int>(1, 18);
  counts.load(path_resolver_.resolve("postprocessing/peak_counts.bin"));
  auto peaks = Tensor4D<int>(1, 18, 100, 2);
  peaks.load(path_resolver_.resolve("postprocessing/peaks.bin"));
  auto expected_normalized_peaks = Tensor4D<float>(1, 18, 100, 2);
  expected_normalized_peaks.load(path_resolver_.resolve("postprocessing/normalized_peaks.bin"));

  auto normalized_peaks = Tensor4D<float>(1, 18, 100, 2);

//  when:
  peak_finder.run(1, counts, peaks, cmap, normalized_peaks);

//  then:
  EXPECT_TRUE(Tensor4D<float>::is_content_similar(normalized_peaks, expected_normalized_peaks, 0.001f));
}

}