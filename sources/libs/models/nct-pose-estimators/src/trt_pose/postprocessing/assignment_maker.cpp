#include "nct_pose_estimators/trt_pose/postprocessing/assignment_maker.hpp"
#include "parse/munkres.hpp"
#include "../logging.hpp"

namespace nct::ml::pose {

AssignmentMaker::AssignmentMaker(const TRTPoseModelConfig &model_config,
                                 const TRTPosePostprocessingConfig &postprocessing_config) :
    model_config_(model_config),
    postprocessing_config_(postprocessing_config),
    validator_(model_config_, postprocessing_config_),
    workspace_size(::trt_pose::parse::assignment_out_workspace(postprocessing_config.max_parts_per_type)) {
  workspace = malloc(workspace_size);

  if (workspace == nullptr) {
    throw NoctuaiError("Out of memory - cannot allocate memory for TRT Pose Assignment Maker workspace");
  }
}

AssignmentMaker::~AssignmentMaker() {
  free(workspace);
}

void AssignmentMaker::run(int batch_size,
                          const Tensor4D<float> &score_graph,
                          const Tensor2D<int> &counts,
                          const Tensor2D<int> &topology,
                          Tensor4D<int> &connections) const {
  Log::debug(LOG_TAG, fmt::format("Running assignment maker on batch size of : {}", batch_size));

  validator_.check_score_graph(score_graph, batch_size);
  validator_.check_counts(counts, batch_size);
  validator_.check_topology(topology);
  validator_.check_connections(connections, batch_size);

  memset(connections.cpu_ptr(), 0xFF, connections.size_bytes);

  ::trt_pose::parse::assignment_out_nk(
      connections.cpu_ptr(),
      score_graph.cpu_ptr(),
      topology.cpu_ptr(),
      counts.cpu_ptr(),
      batch_size,
      model_config_.num_body_parts,
      model_config_.num_joints,
      postprocessing_config_.max_parts_per_type,
      postprocessing_config_.score_threshold,
      workspace
  );

}

}
