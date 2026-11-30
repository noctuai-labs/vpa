#include "nct_pose_estimators/trt_pose/postprocessing/topology_builder.hpp"

namespace nct::ml::pose {

TopologyBuilder::TopologyBuilder(const TRTPoseModelConfig &model_config,
                                 const TRTPosePostprocessingConfig &postprocessing_config) :
    model_config_(model_config), postprocessing_config_(postprocessing_config) {

}

Tensor2D<int> TopologyBuilder::build_topology() const {
  auto topology = Tensor2D<int>(model_config_.num_joints, 4);

  for (auto i = 0; i < model_config_.num_joints; i++) {
    std::vector<int> skel_item = postprocessing_config_.mapping[i];
    topology[i][0] = 2 * i;
    topology[i][1] = 2 * i + 1;
    topology[i][2] = skel_item[0] - 1;
    topology[i][3] = skel_item[1] - 1;
  }

  return topology;
}

}