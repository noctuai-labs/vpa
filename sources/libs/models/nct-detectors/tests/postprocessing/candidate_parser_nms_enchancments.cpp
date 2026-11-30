#include <gtest/gtest.h>
#include <nct_detectors/postprocessing/candidate_parser.hpp>

namespace nct::ml {

class NMSEnchancementNewConfidenceCalculatorTest : public ::testing::Test {
 protected:
  CandidateParserSettings settings = CandidateParserSettings{
      0.8f,
      {0, 1},
      ConfidenceEnhancementSettings{
          0.73f,
          0.05f
      }
  };

  Rect<float> box = Rect<float>(100.f, 100.f, 200.f, 200.f);
};

TEST_F(NMSEnchancementNewConfidenceCalculatorTest, CheckDefaultConfidences) {
//  given:
  auto prev_detections = std::map<int, DetectionCandidates>();

//  when:
  auto new_thresholds = NMSEnchancementNewConfidenceCalculator::get_thresholds(prev_detections, settings);

//  then:
  auto expected_thresholds = std::map<int, float>({
                                                      {0, 0.8f},
                                                      {1, 0.8f}
                                                  });
  EXPECT_EQ(new_thresholds, expected_thresholds);
}

TEST_F(NMSEnchancementNewConfidenceCalculatorTest, CheckWithSingleDetected) {
//  given:
  auto prev_detections = std::map<int, DetectionCandidates>({
                                                                {0, {DetectionCandidate(box, 0.82f)}}
                                                            });

//  when:
  auto new_thresholds = NMSEnchancementNewConfidenceCalculator::get_thresholds(prev_detections, settings);

//  then:
  EXPECT_EQ(new_thresholds.at(0), 0.0f);  // new threshold from the equation: 0.8 * 0.95 + threshold * 0.05 = 0.8
  EXPECT_EQ(new_thresholds.at(1), 0.8f);
}

TEST_F(NMSEnchancementNewConfidenceCalculatorTest, CheckWithDetectedLowerThresholdBound) {
//  given:
  auto prev_detections = std::map<int, DetectionCandidates>({
                                                                {0, {DetectionCandidate(box, 0.9f), DetectionCandidate(box, 0.84f), DetectionCandidate(box, 0.81f)}}
                                                            });

//  when:
  auto new_thresholds = NMSEnchancementNewConfidenceCalculator::get_thresholds(prev_detections, settings);

//  then:
  EXPECT_EQ(new_thresholds.at(0), 0.0f);  // new threshold from the equation: 0.9 * 0.95 + threshold * 0.05 > 0.8 // potencjalnie rzedu 0.03f
  EXPECT_EQ(new_thresholds.at(1), 0.8f);
}
}