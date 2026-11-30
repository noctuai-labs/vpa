#pragma once
#include "nct_core/ml/tasks/pose_estimation.hpp"
#include "telemetry.hpp"

#include <boost/circular_buffer.hpp>

namespace nct::ml {

struct ActionScore {
  Action action;
  float score;

  ActionScore() = default;
  explicit ActionScore(Action action, float score);

  bool operator==(const ActionScore &rhs) const;
  bool operator!=(const ActionScore &rhs) const;
};

class ActionScores {
 public:
  float standing = 0.f;
  float walking = 0.f;
  float running = 0.f;
  float falling = 0.f;
  float fighting = 0.f;

  static constexpr int NUM_CLASSES = 5;

  ActionScores() = default;
  explicit ActionScores(float standing, float walking, float running, float falling, float fighting);

  [[nodiscard]] ActionScore get_most_probable_score() const;
  [[nodiscard]] float get_anomaly_score() const;

  bool operator==(const ActionScores &rhs) const;
  bool operator!=(const ActionScores &rhs) const;

  [[nodiscard]] static bool are_close(const ActionScores &lhs, const ActionScores &rhs, float tolerance);

 private:
  float best_score = 0.f;
  Action best_action = Action::UNKNOWN;
};

class SkeletonSequence {
 public:
  SkeletonSequence(size_t max_length_ = 80);
  explicit SkeletonSequence(const std::vector<Skeleton> &skeletons, size_t max_length_ = 80);

  void add_skeleton(const Skeleton &skeleton);
  size_t max_length;
  size_t size() const;

  auto begin() const { return skeletons_.begin(); }
  auto begin() { return skeletons_.begin(); }
  auto end() const { return skeletons_.end(); }
  auto end() { return skeletons_.end(); }
  Skeleton &operator[](size_t idx) { return skeletons_[idx]; }
  const Skeleton &operator[](size_t idx) const { return skeletons_[idx]; }

  AbsoluteBox bbox = AbsoluteBox(0, 0, 0, 0);

 private:
  size_t current_size = 0;
  boost::circular_buffer<Skeleton> skeletons_;

  void calculate_new_bbox();
  void bbox_sum(const AbsoluteBox &new_bbox);
};

using SequenceReferences = std::vector<std::reference_wrapper<const SkeletonSequence>>;

[[nodiscard]] SequenceReferences to_sequence_references(const std::vector<SkeletonSequence> &sequences);

class AActionClassifierModelRunner : public AModelRunner {
 public:
  explicit AActionClassifierModelRunner(std::unique_ptr<IModelInstance> &&model_instance)
      : model_instance_(std::move(model_instance)) {}

  virtual std::vector<ActionScores> run(const SequenceReferences &sequences) = 0;

 protected:
  std::unique_ptr<IModelInstance> model_instance_;
};

}