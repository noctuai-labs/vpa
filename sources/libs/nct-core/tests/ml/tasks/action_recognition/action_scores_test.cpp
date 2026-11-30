#include <gtest/gtest.h>
#include <nct_core/ml/tasks/action_recognition.hpp>

namespace nct::ml::har {

class ActionScoreTests : public ::testing::Test {

};

TEST_F(ActionScoreTests, CheckBestAction) {
//  given:

  auto standing_action_scores = ActionScores(.9f, .025f, .025f, .025f, .025f);
  auto walking_action_scores = ActionScores(.025f, .9f, .025f, .025f, .025f);
  auto running_action_scores = ActionScores(.025f, .025f, .9f, .025f, .025f);
  auto falling_action_scores = ActionScores(.025f, .025f, .025f, .9f, .025f);
  auto fighting_action_scores = ActionScores(.025f, .025f, .025f, .025f, .9f);
  auto unknown_action_scores = ActionScores(0.f, 0.f, 0.f, 0.f, 0.f);

//  then:
  EXPECT_EQ(standing_action_scores.get_most_probable_score(), ActionScore(Action::STANDING, .9f));
  EXPECT_EQ(walking_action_scores.get_most_probable_score(), ActionScore(Action::WALKING, .9f));
  EXPECT_EQ(running_action_scores.get_most_probable_score(), ActionScore(Action::RUNNING, .9f));
  EXPECT_EQ(falling_action_scores.get_most_probable_score(), ActionScore(Action::FALLING, .9f));
  EXPECT_EQ(fighting_action_scores.get_most_probable_score(), ActionScore(Action::FIGHTING, .9f));
  EXPECT_EQ(unknown_action_scores.get_most_probable_score(), ActionScore(Action::UNKNOWN, .0f));
}
}