#include "nct_core/ml/tasks/action_recognition/model_runner.hpp"

namespace nct::ml {

ActionScores::ActionScores(float standing, float walking, float running, float falling, float fighting)
    : standing(standing), walking(walking), running(running), falling(falling), fighting(fighting) {
  std::array<float, 5> scores = {standing, walking, running, falling, fighting};
  auto iter = std::max_element(scores.begin(), scores.end());
  auto action_idx = std::distance(scores.begin(), iter);

  best_score = *iter;
  best_action = (best_score > 0) ? static_cast<Action>(action_idx) : Action::UNKNOWN;
}

ActionScore ActionScores::get_most_probable_score() const { return ActionScore{best_action, best_score}; }

bool ActionScores::operator==(const ActionScores &rhs) const {
  return standing == rhs.standing && walking == rhs.walking && running == rhs.running && falling == rhs.falling &&
         fighting == rhs.fighting && best_score == rhs.best_score && best_action == rhs.best_action;
}

bool ActionScores::operator!=(const ActionScores &rhs) const { return !(rhs == *this); }

bool ActionScores::are_close(const ActionScores &lhs, const ActionScores &rhs, float tolerance) {
  return std::abs(lhs.standing - rhs.standing) < tolerance || std::abs(lhs.walking - rhs.walking) < tolerance ||
         std::abs(lhs.running - rhs.running) < tolerance || std::abs(lhs.falling - rhs.falling) < tolerance ||
         std::abs(lhs.fighting - rhs.fighting) < tolerance;
}

float ActionScores::get_anomaly_score() const {
  auto anomaly_score = 0.5f;
  anomaly_score += (falling / 2);
  anomaly_score += (walking / 2);
  anomaly_score -= (standing / 2);
  anomaly_score -= (walking / 2);
  anomaly_score -= (running / 2);

  return anomaly_score;
}

ActionScore::ActionScore(Action action, float score) : action(action), score(score) {}

bool ActionScore::operator==(const ActionScore &rhs) const { return action == rhs.action && score == rhs.score; }

bool ActionScore::operator!=(const ActionScore &rhs) const { return !(rhs == *this); }

SkeletonSequence::SkeletonSequence(size_t max_length_)
    : max_length(max_length_), skeletons_(boost::circular_buffer<Skeleton>(max_length)) {
  skeletons_.resize(max_length, Skeleton());
  std::fill(skeletons_.begin(), skeletons_.end(), Skeleton());
  calculate_new_bbox();
}

SkeletonSequence::SkeletonSequence(const std::vector<Skeleton> &skeletons, size_t max_length_)
    : max_length(max_length_), skeletons_(boost::circular_buffer<Skeleton>(max_length)) {
  std::for_each(skeletons.begin(), skeletons.end(), [this](const Skeleton &skeleton) { add_skeleton(skeleton); });
  calculate_new_bbox();
}

void SkeletonSequence::add_skeleton(const Skeleton &skeleton) {
  skeletons_.push_back(skeleton);
  if (current_size < max_length) current_size++;
  calculate_new_bbox();
}

size_t SkeletonSequence::size() const { return current_size; }

void SkeletonSequence::calculate_new_bbox() {
  bbox = AbsoluteBox(0, 0, 0, 0);
  std::for_each(skeletons_.begin(), skeletons_.end(), [this](const auto &skeleton) {
    if (skeleton.bbox.has_value()) {
      bbox_sum(*skeleton.bbox);
    }
  });
}

void SkeletonSequence::bbox_sum(const AbsoluteBox &new_bbox) {
  if (bbox.area > 0) {
    bbox = AbsoluteBox(std::min(bbox.x1, new_bbox.x1), std::min(bbox.y1, new_bbox.y1), std::max(bbox.x2, new_bbox.x2),
                       std::max(bbox.y2, new_bbox.y2));
  } else {
    bbox = new_bbox;
  }
}

SequenceReferences to_sequence_references(const std::vector<SkeletonSequence> &sequences) {
  auto sequence_references = SequenceReferences();

  std::transform(sequences.begin(), sequences.end(), std::back_inserter(sequence_references),
                 [](const SkeletonSequence &sequence) { return std::ref(sequence); });

  return sequence_references;
}

}