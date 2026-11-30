#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessing/assignment_maker.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml::pose {

class AssignmentMakerTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(AssignmentMakerTests, CheckPythonResultCorrectness) {
//  given:
  auto assignment_maker = AssignmentMaker();

  auto score_graph = Tensor4D<float>(1, 21, 100, 100);
  score_graph.load(path_resolver_.resolve("postprocessing/score_graph.bin"));
  auto counts = Tensor2D<int>(1, 18);
  counts.load(path_resolver_.resolve("postprocessing/peak_counts.bin"));
  auto topology = Tensor2D<int>(21, 4);
  topology.load(path_resolver_.resolve("postprocessing/topology.bin"));
  auto expected_connections = Tensor4D<int>(1, 21, 2, 100);
  expected_connections.load(path_resolver_.resolve("postprocessing/connections.bin"));

  auto connections = Tensor4D<int>(1, 21, 2, 100);

//  when:
  assignment_maker.run(1, score_graph, counts, topology, connections);

//  then:
  EXPECT_EQ(connections, expected_connections);
}

}