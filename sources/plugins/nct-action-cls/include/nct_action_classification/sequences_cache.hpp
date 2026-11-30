#pragma once
#include <nct_plugin_common/temporal_state.hpp>
#include <nct_core/ml/tasks/pose_estimation.hpp>
#include <nct_core/ml/tasks/action_recognition.hpp>

namespace nct::ml {

class SequenceAppender : public IProcessor<Skeleton, SkeletonSequence> {
 public:
  void update(const Skeleton &val) override { sequence_.add_skeleton(val); }

  const SkeletonSequence &value() const override { return sequence_; }

 private:
  SkeletonSequence sequence_;
};

using SequenceCache = TemporalState<SequenceAppender, Skeleton, SkeletonSequence>;
}