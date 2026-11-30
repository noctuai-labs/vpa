#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessing/parts_connector.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml::pose {

class PartsConnectorTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(PartsConnectorTests, CheckPythonResultCorrectness) {
//  given:
  auto parts_connector = PartsConnector();

  auto score_graph = Tensor4D<float>(1, 21, 100, 100);
  score_graph.load(path_resolver_.resolve("postprocessing/score_graph.bin"));


  auto connections = Tensor4D<int>(1, 21, 2, 100);
  connections.load(path_resolver_.resolve("postprocessing/connections.bin"));
  auto counts = Tensor2D<int>(1, 18);
  counts.load(path_resolver_.resolve("postprocessing/peak_counts.bin"));
  auto topology = Tensor2D<int>(21, 4);
  topology.load(path_resolver_.resolve("postprocessing/topology.bin"));

  auto expected_object_counts = Tensor1D<int>(1);
  expected_object_counts.load(path_resolver_.resolve("postprocessing/object_counts.bin"));
  auto expected_objects = Tensor3D<int>(1, 100, 18);
  expected_objects.load(path_resolver_.resolve("postprocessing/objects.bin"));

  auto object_counts = Tensor1D<int>(1);
  auto objects = Tensor3D<int>(1, 100, 18);

//  when:

  parts_connector.run(1, connections, counts, topology, object_counts, objects);

//  then:
  EXPECT_EQ(object_counts, expected_object_counts);
  EXPECT_EQ(objects, expected_objects);
}

}