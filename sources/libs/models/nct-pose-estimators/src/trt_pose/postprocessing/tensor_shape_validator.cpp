#include "nct_pose_estimators/trt_pose/postprocessing/tensor_shape_validator.hpp"
#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct::ml::pose {

TensorShapeValidator::TensorShapeValidator(const TRTPoseModelConfig &model_config,
                                           const TRTPosePostprocessingConfig &postprocessing_config) :
    model_config_(model_config), postprocessing_config_(postprocessing_config) {

}

template<size_t S>
bool check_shape_with_batch_at_least(const std::array<int, S>& actual, const std::array<int, S>& expected) {
  for (int i = 1; i < S; i++) {
    if (actual[i] != expected[i]) {
      return false;
    }
  }

  return (actual[0] >= expected[0]);
}

template<size_t S>
void throw_error(std::string_view tensor_name, const std::array<int, S> &expected, const std::array<int, S> &actual) {
  throw InvalidTensorShape(fmt::format("{} tensor shape is invalid. Expected: [{}], got: [{}]",
                                       tensor_name,
                                       fmt::join(expected, ", "),
                                       fmt::join(actual, ", ")));
}

void TensorShapeValidator::check_cmap(const Tensor4D<float> &cmap, int batch_size) const {
  auto &cmap_res = model_config_.cmap_resolution;

  auto expected_shape =
      std::array<int, 4>{batch_size, model_config_.num_body_parts, cmap_res.height, cmap_res.width};

  if (!check_shape_with_batch_at_least(cmap.shape(), expected_shape)) {
    throw_error("CMAP", expected_shape, cmap.shape());
  }
}

void TensorShapeValidator::check_paf(const Tensor4D<float> &paf, int batch_size) const {
  auto &paf_res = model_config_.paf_resolution;

  auto expected_shape =
      std::array<int, 4>{batch_size, 2 * model_config_.num_joints, paf_res.height, paf_res.width};

  if (!check_shape_with_batch_at_least(paf.shape(), expected_shape)) {
    throw_error("PAF", expected_shape, paf.shape());
  }
}

void TensorShapeValidator::check_peaks(const Tensor4D<int> &peaks, int batch_size) const {
  auto expected_shape =
      std::array<int, 4>{batch_size, model_config_.num_body_parts, postprocessing_config_.max_parts_per_type, 2};

  if (!check_shape_with_batch_at_least(peaks.shape(), expected_shape)) {
    throw_error("Peaks", expected_shape, peaks.shape());
  }
}

void TensorShapeValidator::check_normalized_peaks(const Tensor4D<float> &normalized_peaks, int batch_size) const {
  auto expected_shape =
      std::array<int, 4>{batch_size, model_config_.num_body_parts, postprocessing_config_.max_parts_per_type, 2};

  if (!check_shape_with_batch_at_least(normalized_peaks.shape(), expected_shape)) {
    throw_error("NormalizedPeaks", expected_shape, normalized_peaks.shape());
  }
}

void TensorShapeValidator::check_peak_confidences(const Tensor3D<float> &peak_confidences, int batch_size) const {
  auto expected_shape =
      std::array<int, 3>{batch_size, model_config_.num_body_parts, postprocessing_config_.max_parts_per_type};

  if (!check_shape_with_batch_at_least(peak_confidences.shape(), expected_shape)) {
    throw_error("PeakConfidences", expected_shape, peak_confidences.shape());
  }
}

void TensorShapeValidator::check_score_graph(const Tensor4D<float> &score_graph, int batch_size) const {
  auto expected_shape =
      std::array<int, 4>{batch_size, model_config_.num_joints, postprocessing_config_.max_parts_per_type,
                         postprocessing_config_.max_parts_per_type};

  if (!check_shape_with_batch_at_least(score_graph.shape(), expected_shape)) {
    throw_error("ScoreGraph", expected_shape, score_graph.shape());
  }
}

void TensorShapeValidator::check_connections(const Tensor4D<int> &connections, int batch_size) const {
  auto expected_shape =
      std::array<int, 4>{batch_size, model_config_.num_joints, 2, postprocessing_config_.max_parts_per_type};

  if (!check_shape_with_batch_at_least(connections.shape(), expected_shape)) {
    throw_error("Connections", expected_shape, connections.shape());
  }
}

void TensorShapeValidator::check_objects(const Tensor3D<int> &objects, int batch_size) const {
  auto expected_shape =
      std::array<int, 3>{batch_size, postprocessing_config_.max_objects_no, model_config_.num_body_parts};

  if (!check_shape_with_batch_at_least(objects.shape(), expected_shape)) {
    throw_error("Objects", expected_shape, objects.shape());
  }
}

void TensorShapeValidator::check_counts(const Tensor2D<int> &counts, int batch_size) const {
  auto expected_shape =
      std::array<int, 2>{batch_size, model_config_.num_body_parts};

  if (!check_shape_with_batch_at_least(counts.shape(), expected_shape)) {
    throw_error("Counts", expected_shape, counts.shape());
  }
}

void TensorShapeValidator::check_object_counts(const Tensor1D<int> &object_counts, int batch_size) const {
  auto expected_shape = std::array<int, 1>{batch_size};

  if (!check_shape_with_batch_at_least(object_counts.shape(), expected_shape)) {
    throw_error("ObjectCounts", expected_shape, object_counts.shape());
  }
}

void TensorShapeValidator::check_topology(const Tensor2D<int> &topology) const {
  auto expected_shape = std::array<int, 2>{model_config_.num_joints, 4};

  if (topology.shape() != expected_shape) {
    throw_error("Topology", expected_shape, topology.shape());
  }
}


}
