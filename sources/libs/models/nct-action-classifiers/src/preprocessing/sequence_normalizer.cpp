#include "nct_action_classifiers/preprocessing/sequence_normalizer.hpp"

namespace nct::ml::har {

constexpr float MIN_SEQ_WIDTH = 0.00001f;
constexpr float MIN_SEQ_HEIGHT = 0.00001f;

void SequenceNormalizer::normalize(const SkeletonSequence &sequence, Tensor3D<float> &output) const {
  check_tensors_dims(sequence, output);
  output.clear();

  const auto seq_width = std::max(static_cast<float>(sequence.bbox.width), MIN_SEQ_WIDTH);
  const auto seq_height = std::max(static_cast<float>(sequence.bbox.height), MIN_SEQ_HEIGHT);
  const auto &seq_box = sequence.bbox;

  auto skeleton_idx = 0;

  for (const auto &skeleton : sequence) {
    auto point_idx = 0;
    for (const auto &point : skeleton) {
      if (point.score < 1e-5) {
        output[0][skeleton_idx][point_idx] = 0.0f;
        output[1][skeleton_idx][point_idx] = 0.0f;
      } else {
        const auto &coords = point.coords;
        output[0][skeleton_idx][point_idx] = (coords.x - seq_box.x1) / seq_width - 0.5f;
        output[1][skeleton_idx][point_idx] = (coords.y - seq_box.y1) / seq_height - 0.5f;
      }
      point_idx++;
    }
    skeleton_idx++;
  }
}

void SequenceNormalizer::check_tensors_dims(const SkeletonSequence &seq, const Tensor3D<float> &output) const {
  const auto &output_dims = output.shape();

  if (output_dims[0] != 2 ||
      output_dims[1] != seq.max_length ||
      output_dims[2] != pose::Skeleton::length) {
    throw InvalidArgument(fmt::format(
        "Tensor is not suitable shape, Expected tensor of: [{}, {}, {}], but got: [{}, {}, {}]",
        2, seq.max_length, pose::Skeleton::length,
        output_dims[0], output_dims[1], output_dims[2])
    );
  }
}

void SequenceNormalizer::normalize(const SequenceReferences &sequences, Tensor4D<float> &output) const {
  auto idx = 0;
  std::for_each(
      sequences.begin(),
      sequences.end(),
      [this, &output, &idx](const SkeletonSequence &sequence) {
        auto output_part = output[idx++];
        normalize(sequence, output_part);
      }
  );
}

}
