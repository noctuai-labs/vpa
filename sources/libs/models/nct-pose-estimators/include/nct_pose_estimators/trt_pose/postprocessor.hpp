#pragma once
#include "model_config.hpp"

#include "postprocessing/peak_finder.hpp"
#include "postprocessing/postprocesing_params.hpp"
#include <nct_core/ml/tasks/pose_estimation.hpp>
#include <nct_core/ml/tensor.hpp>
#include <vector>

#include "postprocessing/peak_finder.hpp"
#include "postprocessing/peak_refiner.hpp"
#include "postprocessing/score_graph_builder.hpp"
#include "postprocessing/assignment_maker.hpp"
#include "postprocessing/parts_connector.hpp"
#include "postprocessing/skeletons_extractor.hpp"
#include "postprocessing/skeletons_filter.hpp"

namespace nct::ml::pose {

class TRTPosePostprocessor {
 public:
  explicit TRTPosePostprocessor(int max_batch,
                                const TRTPoseModelConfig &model_config = {},
                                const TRTPosePostprocessingConfig &postprocessing_config = {});

  [[nodiscard]] std::vector<Skeletons> run(int batch_size,
                                           const Tensor4D<float> &cmap,
                                           const Tensor4D<float> &paf,
                                           const std::vector<PostprocessingParams> &postprocessing_params);
 private:
  TRTPoseModelConfig model_config_;
  TRTPosePostprocessingConfig postprocessing_config_;
  int max_batch_;

  Tensor2D<int> counts;
  Tensor4D<int> peaks;
  Tensor3D<float> peak_confidences;
  Tensor4D<float> score_graph;
  Tensor4D<float> normalized_peaks;
  Tensor4D<int> connections;
  Tensor1D<int> object_counts;
  Tensor3D<int> objects;
  Tensor2D<int> topology;

  PeakFinder peak_finder_;
  PeakRefiner peak_refiner_;
  ScoreGraphBuilder score_graph_builder_;
  AssignmentMaker assignment_maker_;
  PartsConnector parts_connector_;
  SkeletonsExtractor skeletons_extractor_;
  SkeletonsFilter skeletons_filter_;
};
}