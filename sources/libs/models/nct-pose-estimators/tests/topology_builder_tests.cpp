#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessing/topology_builder.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml::pose {

class TopologyBuilderTest : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(TopologyBuilderTest, CheckTopologyValid) {
//    given:
  auto builder = TopologyBuilder();

  auto expected_topology = Tensor2D<int>(21, 4);
  expected_topology.load(path_resolver_.resolve("postprocessing/topology.bin"));

//  when:
  auto topology = builder.build_topology();

//  then:
  EXPECT_EQ(expected_topology, topology);
}

}
