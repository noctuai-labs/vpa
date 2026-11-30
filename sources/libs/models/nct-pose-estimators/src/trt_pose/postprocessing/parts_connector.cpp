#include "nct_pose_estimators/trt_pose/postprocessing/parts_connector.hpp"
#include "parse/connect_parts.hpp"
#include "../logging.hpp"

namespace nct::ml::pose {

PartsConnector::PartsConnector(const TRTPoseModelConfig &model_config,
                               const TRTPosePostprocessingConfig &postprocessing_config) :
    model_config_(model_config), postprocessing_config_(postprocessing_config),
    validator_(model_config_, postprocessing_config_),
    workspace_size(::trt_pose::parse::connect_parts_out_workspace(model_config.num_joints,
                                                                  postprocessing_config.max_parts_per_type)) {
  workspace = malloc(workspace_size);

  if (workspace == nullptr) {
    throw NoctuaiError("Out of memory - cannot allocate memory for TRT Pose Assignment Maker workspace");
  }
}

PartsConnector::~PartsConnector() {
  free(workspace);
}

void PartsConnector::run(int batch_size,
                         const Tensor4D<int> &connections,
                         const Tensor2D<int> &counts,
                         const Tensor2D<int> &topology,
                         Tensor1D<int> &object_counts,
                         Tensor3D<int> &objects) const {
  Log::debug(LOG_TAG, fmt::format("Running parts connector on batch size of : {}", batch_size));

  validator_.check_connections(connections, batch_size);
  validator_.check_counts(counts, batch_size);
  validator_.check_topology(topology);
  validator_.check_object_counts(object_counts, batch_size);
  validator_.check_objects(objects, batch_size);

  object_counts.clear();
  objects.clear();

  ::trt_pose::parse::connect_parts_out_batch(
      object_counts.cpu_ptr(),
      objects.cpu_ptr(),
      connections.cpu_ptr(),
      topology.cpu_ptr(),
      counts.cpu_ptr(),
      batch_size,
      model_config_.num_joints,
      model_config_.num_body_parts,
      postprocessing_config_.max_parts_per_type,
      postprocessing_config_.max_objects_no,
      workspace
  );
}

}