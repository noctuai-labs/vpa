#include "nct_pose_estimators/trt_pose/postprocessor.hpp"
#include "nct_pose_estimators/trt_pose/postprocessing/topology_builder.hpp"
#include "../logging.hpp"

namespace nct::ml::pose {

auto create_counts_tensor(int max_batch,
                          const TRTPoseModelConfig &model_cfg) {
  return Tensor2D<int>(max_batch, model_cfg.num_body_parts);
}

auto create_peaks_tensor(int max_batch,
                         const TRTPoseModelConfig &model_cfg,
                         const TRTPosePostprocessingConfig &postprocessor_cfg) {
  return Tensor4D<int>(max_batch,
                       model_cfg.num_body_parts,
                       postprocessor_cfg.max_parts_per_type,
                       2);
}

auto create_peak_confidences_tensor(int max_batch,
                                    const TRTPoseModelConfig &model_cfg,
                                    const TRTPosePostprocessingConfig &postprocessor_cfg) {
  return Tensor3D<float>(max_batch, model_cfg.num_body_parts, postprocessor_cfg.max_parts_per_type);
}

auto create_score_graph_tensor(int max_batch,
                               const TRTPoseModelConfig &model_cfg,
                               const TRTPosePostprocessingConfig &postprocessor_cfg) {
  return Tensor4D<float>(max_batch,
                         model_cfg.num_joints,
                         postprocessor_cfg.max_parts_per_type,
                         postprocessor_cfg.max_parts_per_type);
}

auto create_normalized_peaks_tensor(int max_batch,
                                    const TRTPoseModelConfig &model_cfg,
                                    const TRTPosePostprocessingConfig &postprocessor_cfg) {
  return Tensor4D<float>(max_batch, model_cfg.num_body_parts, postprocessor_cfg.max_parts_per_type, 2);
}

auto create_connections_tensor(int max_batch,
                               const TRTPoseModelConfig &model_cfg,
                               const TRTPosePostprocessingConfig &postprocessor_cfg) {
  return Tensor4D<int>(max_batch, model_cfg.num_joints, 2, postprocessor_cfg.max_parts_per_type);
}

auto create_object_counts_tensor(int max_batch) {
  return Tensor1D<int>(max_batch);
}

auto create_objects_tensor(int max_batch,
                           const TRTPoseModelConfig &model_cfg,
                           const TRTPosePostprocessingConfig &postprocessor_cfg) {
  return Tensor3D<int>(max_batch, postprocessor_cfg.max_objects_no, model_cfg.num_body_parts);
}

auto create_topology_tensor(const TRTPoseModelConfig &model_cfg,
                            const TRTPosePostprocessingConfig &postprocessor_cfg) {
  return TopologyBuilder(model_cfg, postprocessor_cfg).build_topology();
}

TRTPosePostprocessor::TRTPosePostprocessor(int max_batch,
                                           const TRTPoseModelConfig &model_config,
                                           const TRTPosePostprocessingConfig &postprocessing_config) :
    model_config_(model_config),
    postprocessing_config_(postprocessing_config),
    max_batch_(max_batch),
    counts(create_counts_tensor(max_batch, model_config)),
    peaks(create_peaks_tensor(max_batch, model_config, postprocessing_config)),
    peak_confidences(create_peak_confidences_tensor(max_batch, model_config, postprocessing_config)),
    score_graph(create_score_graph_tensor(max_batch, model_config, postprocessing_config)),
    normalized_peaks(create_normalized_peaks_tensor(max_batch, model_config, postprocessing_config)),
    connections(create_connections_tensor(max_batch, model_config, postprocessing_config)),
    object_counts(create_object_counts_tensor(max_batch)),
    objects(create_objects_tensor(max_batch, model_config, postprocessing_config)),
    topology(create_topology_tensor(model_config, postprocessing_config)),
    peak_finder_(model_config, postprocessing_config),
    peak_refiner_(model_config, postprocessing_config),
    score_graph_builder_(model_config, postprocessing_config),
    assignment_maker_(model_config, postprocessing_config),
    parts_connector_(model_config, postprocessing_config),
    skeletons_extractor_(model_config, postprocessing_config) {

}

std::vector<Skeletons> TRTPosePostprocessor::run(int batch_size,
                                                 const Tensor4D<float> &cmap,
                                                 const Tensor4D<float> &paf,
                                                 const std::vector<PostprocessingParams> &postprocessing_params) {
  if (batch_size > max_batch_) {
    throw InvalidArgument("Cannot run postprocessor on batch size grater than configured");
  }

  Log::debug(LOG_TAG, fmt::format("Running postprocessor on batch size of: {}", batch_size));

  peak_finder_.run(batch_size, cmap, counts, peak_confidences, peaks);
  peak_refiner_.run(batch_size, counts, peaks, cmap, normalized_peaks);
  score_graph_builder_.run(batch_size, paf, counts, normalized_peaks, topology, score_graph);
  assignment_maker_.run(batch_size, score_graph, counts, topology, connections);
  parts_connector_.run(batch_size, connections, counts, topology, object_counts, objects);
  auto extracted_skeletons =
      skeletons_extractor_.run(batch_size, normalized_peaks, objects, object_counts, peak_confidences);

  return skeletons_filter_.run(extracted_skeletons, postprocessing_params);
}

}
