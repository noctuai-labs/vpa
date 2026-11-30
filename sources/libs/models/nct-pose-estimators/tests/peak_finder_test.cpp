#include <gtest/gtest.h>
#include <nct_core/tests/assets.hpp>
#include <nct_pose_estimators/trt_pose/postprocessing/peak_finder.hpp>

namespace nct::ml::pose {

class PeakFinderTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(PeakFinderTests, CheckPythonResultCorrectness) {
//  given:
  auto peak_finder = PeakFinder();

  auto cmap = Tensor4D<float>(1, 18, 56, 56);
  cmap.load(path_resolver_.resolve("postprocessing/cmap.bin"));

  auto expected_counts = Tensor2D<int>(1, 18);
  expected_counts.load(path_resolver_.resolve("postprocessing/peak_counts.bin"));
  auto expected_peaks = Tensor4D<int>(1, 18, 100, 2);
  expected_peaks.load(path_resolver_.resolve("postprocessing/peaks.bin"));
  auto expected_peak_confidences = Tensor3D<float>(1, 18, 100);
  expected_peak_confidences.load(path_resolver_.resolve("postprocessing/peak_confidences.bin"));

  auto counts = Tensor2D<int>(1, 18);
  auto peak_confidences = Tensor3D<float>(1, 18, 100);
  auto peaks = Tensor4D<int>(1, 18, 100, 2);

//  when:
  peak_finder.run(1, cmap, counts, peak_confidences, peaks);

//  then:
  EXPECT_EQ(counts, expected_counts);
  EXPECT_EQ(peak_confidences, expected_peak_confidences);
  EXPECT_EQ(peaks, expected_peaks);
}

}

