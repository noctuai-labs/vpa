#include "nct_pose_estimators/trt_pose/postprocessing/score_graph_builder.hpp"
#include "parse/paf_score_graph.hpp"
#include "../logging.hpp"

namespace nct::ml::pose {

ScoreGraphBuilder::ScoreGraphBuilder(const TRTPoseModelConfig &model_config,
                                     const TRTPosePostprocessingConfig &postprocessing_config) :
    model_config_(model_config),
    postprocessing_config_(postprocessing_config),
    validator_(model_config_, postprocessing_config_) {

}

void ScoreGraphBuilder::run(int batch_size,
                            const Tensor4D<float> &paf,
                            const Tensor2D<int> &counts,
                            const Tensor4D<float> &normalized_peaks,
                            const Tensor2D<int> &topology,
                            Tensor4D<float> &score_graph) const {
  Log::debug(LOG_TAG, fmt::format("Running score graph builder on batch size of : {}", batch_size));

  score_graph.clear();

  validator_.check_paf(paf, batch_size);
  validator_.check_counts(counts, batch_size);
  validator_.check_normalized_peaks(normalized_peaks, batch_size);
  validator_.check_topology(topology);
  validator_.check_score_graph(score_graph, batch_size);

  const auto &paf_res = model_config_.paf_resolution;
  ::trt_pose::parse::paf_score_graph_out_nkhw(
      score_graph.cpu_ptr(),
      topology.cpu_ptr(),
      paf.cpu_ptr(),
      counts.cpu_ptr(),
      normalized_peaks.cpu_ptr(),
      batch_size,
      model_config_.num_joints,
      model_config_.num_body_parts,
      paf_res.height,
      paf_res.width,
      postprocessing_config_.max_parts_per_type,
      postprocessing_config_.num_integral_samples
  );
}
}
