#pragma once
#include <nct_core/ml/tasks/action_recognition.hpp>
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::har {

[[nodiscard]] SkeletonSequence to_skeleton_sequence(const Tensor3D<float> &sequence_data);

}