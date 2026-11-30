#pragma once
#include "nct_core/ml/tasks/action_recognition.hpp"
#include <vector>

namespace nct::ml::har {

class SequenceNormalizer {
 public:
  void normalize(const SkeletonSequence& sequence, Tensor3D<float>& output) const;
  void normalize(const SequenceReferences& sequences, Tensor4D<float>& output) const;

 private:
  void check_tensors_dims(const SkeletonSequence& seq, const Tensor3D<float>& output) const;
};
}