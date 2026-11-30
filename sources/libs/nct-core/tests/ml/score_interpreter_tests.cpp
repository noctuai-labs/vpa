#include <nct_core/ml/score_interpreter.hpp>
#include <gtest/gtest.h>

namespace nct::ml {

const auto LOWER_THRESHOLD = 0.3f;
const auto UPPER_THRESHOLD = 0.7f;
const auto BELOW_LOWER_THRESHOLD = 0.2f;
const auto ABOVE_UPPER_THRESHOLD = 0.8f;
const auto SCORE_IN_BETWEEN = 0.5f;

TEST(ScoreInterpreterTest, CheckDetected) {
//when:
  auto result = ScoreInterpreter::evaluate_presence_positive(ABOVE_UPPER_THRESHOLD, LOWER_THRESHOLD, UPPER_THRESHOLD);
//then:
  EXPECT_EQ(result, DetectionStatus::DETECTED);
}

TEST(ScoreInterpreterTest, CheckDetectedOnEdgeOfRange) {
//when:
  auto result = ScoreInterpreter::evaluate_presence_positive(UPPER_THRESHOLD, LOWER_THRESHOLD, UPPER_THRESHOLD);
//then:
  EXPECT_EQ(result, DetectionStatus::DETECTED);
}

TEST(ScoreInterpreterTest, CheckNotDetected) {
//when:
  auto result = ScoreInterpreter::evaluate_presence_positive(BELOW_LOWER_THRESHOLD, LOWER_THRESHOLD, UPPER_THRESHOLD);
//then:
  EXPECT_EQ(result, DetectionStatus::NOT_DETECTED);
}

TEST(ScoreInterpreterTest, CheckNotDetectedOnEdgeOfRange) {
//when:
  auto result = ScoreInterpreter::evaluate_presence_positive(LOWER_THRESHOLD, LOWER_THRESHOLD, UPPER_THRESHOLD);
//then:
  EXPECT_EQ(result, DetectionStatus::NOT_DETECTED);
}

TEST(ScoreInterpreterTest, CheckNotSure) {
//when:
  auto result = ScoreInterpreter::evaluate_presence_positive(SCORE_IN_BETWEEN, LOWER_THRESHOLD, UPPER_THRESHOLD);
//then:
  EXPECT_EQ(result, DetectionStatus::NOT_SURE);
}

TEST(ScoreInterpreterTest, CheckDetected2arg) {
  //when:
  auto result = ScoreInterpreter::evaluate_presence_positive(UPPER_THRESHOLD, UPPER_THRESHOLD);
//then:
  EXPECT_EQ(result, DetectionStatus::DETECTED);
}

TEST(ScoreInterpreterTest, CheckNotDetected2arg) {
  //when:
  auto result = ScoreInterpreter::evaluate_presence_positive(SCORE_IN_BETWEEN, UPPER_THRESHOLD);
//then:
  EXPECT_EQ(result, DetectionStatus::NOT_DETECTED);
}
}
