#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessing/score_graph_builder.hpp>
#include <nct_pose_estimators/trt_pose/postprocessing/topology_builder.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml::pose {

class ScoreGraphBuilderTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(ScoreGraphBuilderTests, CheckPythonResultCorrectness) {
//  given:
  auto score_graph_builder = ScoreGraphBuilder();

  auto paf = Tensor4D<float>(1, 42, 56, 56);
  paf.load(path_resolver_.resolve("postprocessing/paf.bin"));
  auto topology = Tensor2D<int>(21, 4);
  topology.load(path_resolver_.resolve("postprocessing/topology.bin"));
  auto counts = Tensor2D<int>(1, 18);
  counts.load(path_resolver_.resolve("postprocessing/peak_counts.bin"));
  auto normalized_peaks = Tensor4D<float>(1, 18, 100, 2);
  normalized_peaks.load(path_resolver_.resolve("postprocessing/normalized_peaks.bin"));
  auto expected_score_graph = Tensor4D<float>(1, 21, 100, 100);
  expected_score_graph.load(path_resolver_.resolve("postprocessing/score_graph.bin"));

  auto score_graph = Tensor4D<float>(1, 21, 100, 100);

//  when:
  score_graph_builder.run(1, paf, counts, normalized_peaks, topology, score_graph);

//  then:
  EXPECT_TRUE(Tensor4D<float>::is_content_similar(score_graph, expected_score_graph, 0.001f));
}

}