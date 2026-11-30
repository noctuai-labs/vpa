#include <gtest/gtest.h>
#include <nct_detectors/postprocessing/candidate_parser.hpp>
#include <algorithm>
#include <numeric>

namespace nct::ml {

struct Tensors {
  std::unique_ptr<Tensor2D<float>> boxes;
  std::unique_ptr<Tensor1D<int>> classes;
  std::unique_ptr<Tensor1D<float>> scores;
};

Tensors create_tensors(const std::map<int, DetectionCandidates> &candidates_by_class, const Resolution &resolution) {
  auto num_detections = std::accumulate(candidates_by_class.begin(),
                                        candidates_by_class.end(),
                                        0,
                                        [](int val, auto &candidates_entity) {
                                          return val + candidates_entity.second.size();
                                        });

  auto tensors = Tensors{
      std::make_unique<Tensor2D<float>>(num_detections, 4),
      std::make_unique<Tensor1D<int>>(num_detections),
      std::make_unique<Tensor1D<float>>(num_detections)
  };

  auto &boxes = *tensors.boxes;
  auto &scores = *tensors.scores;
  auto &classes = *tensors.classes;

  auto idx = 0;
  for (auto &[class_id, candidates] : candidates_by_class) {
    for (auto &candidate : candidates) {
      boxes[idx][0] = candidate.bbox.y1 / resolution.height;
      boxes[idx][1] = candidate.bbox.x1 / resolution.width;
      boxes[idx][2] = candidate.bbox.y2 / resolution.height;
      boxes[idx][3] = candidate.bbox.x2 / resolution.width;
      classes[idx] = class_id;
      scores[idx] = candidate.score;
      idx++;
    }
  }
  return tensors;
};

class CandidateParserConfidenceEnhancementTests : public ::testing::Test {
 protected:
  Rect<float> b0 = Rect<float>(0, 0, 100, 100);
  Rect<float> b1 = Rect<float>(110, 110, 210, 210); // IoU 0.0 with b0;
  Rect<float> b2 = Rect<float>(0, 50, 100, 100); // IoU 0.5 with b0;
  Rect<float> b3 = Rect<float>(0, 20, 100, 100); // IoU 0.8 with b0;
  Rect<float> b4 = Rect<float>(0, 10, 100, 100); // IoU 0.9 with b0;

  Resolution resolution = Resolution(100, 100);
  CandidateParserSettings settings = CandidateParserSettings{
      0.8f,
      {0, 1},
      ConfidenceEnhancementSettings{
          0.73f,
          0.95
      }
  };
};

TEST_F(CandidateParserConfidenceEnhancementTests, CheckPrecondition) {
  EXPECT_EQ(Rect<float>::iou(b0, b1), 0.0f);
  EXPECT_EQ(Rect<float>::iou(b0, b2), 0.5f);
  EXPECT_EQ(Rect<float>::iou(b0, b3), 0.8f);
  EXPECT_EQ(Rect<float>::iou(b0, b4), 0.9f);
  EXPECT_EQ(Rect<float>::iou(b0, b0), 1.0f);
}

TEST_F(CandidateParserConfidenceEnhancementTests, FindMaxIoUElementEmpty) {
//  given:
  auto candidate = DetectionCandidate(b0, 0.5f);
  auto previous_detections = DetectionCandidates{};

//when:
  auto best_match = CandidateParserFromSeparateTensors::find_max_iou_box(candidate, previous_detections, 0.8f);

// then:
  EXPECT_EQ(best_match, std::nullopt);
}

TEST_F(CandidateParserConfidenceEnhancementTests, FindMaxIoUElementBellowIoUThresholds) {
//  given:
  auto candidate = DetectionCandidate(b0, 0.5f);
  auto previous_detections = DetectionCandidates{DetectionCandidate(b1, 0.8f), DetectionCandidate(b2, 0.8f)};

//when:
  auto best_match = CandidateParserFromSeparateTensors::find_max_iou_box(candidate, previous_detections, 0.8f);

// then:
  EXPECT_EQ(best_match, std::nullopt);
}

TEST_F(CandidateParserConfidenceEnhancementTests, FindMaxIoUElementMeetsIoUThresholds) {
//  given:
  auto candidate = DetectionCandidate(b0, 0.5f);
  auto previous_detections = DetectionCandidates{DetectionCandidate(b3, 0.8f), DetectionCandidate(b2, 0.99f)};

//when:
  auto best_match = CandidateParserFromSeparateTensors::find_max_iou_box(candidate, previous_detections, 0.8f);

// then:
  EXPECT_EQ(best_match, DetectionCandidate(b3, 0.8f));
}

TEST_F(CandidateParserConfidenceEnhancementTests, FindMaxIoUElementMultipleMeetsIoUThresholds) {
//  given:
  auto candidate = DetectionCandidate(b0, 0.5f);
  auto previous_detections = DetectionCandidates{DetectionCandidate(b3, 0.8f), DetectionCandidate(b4, 0.9f)};

//when:
  auto best_match = CandidateParserFromSeparateTensors::find_max_iou_box(candidate, previous_detections, 0.8f);

// then:
  EXPECT_EQ(best_match, DetectionCandidate(b4, 0.9f));
}

TEST_F(CandidateParserConfidenceEnhancementTests, BlankHistoryAllBellowThreshold) {
// given:
  auto tensors = create_tensors({
                                    {0, {DetectionCandidate(b0, 0.3f), DetectionCandidate(b0, 0.35f),
                                         DetectionCandidate(b0, 0.4f)}}
                                },
                                resolution);
  auto previous_detections = std::map<int, DetectionCandidates>();
  auto parser = CandidateParserFromSeparateTensors(resolution, true);
  auto expected_candidates = std::map<int, DetectionCandidates>();

// when:
  auto parsed_candidates = parser.parse(*tensors.boxes, *tensors.classes, *tensors.scores, settings, previous_detections);

// then:
  EXPECT_EQ(parsed_candidates, expected_candidates);
}

TEST_F(CandidateParserConfidenceEnhancementTests, BlankHistorySomeAboveThreshold) {
// given:
  auto tensors = create_tensors({
                                    {0, {DetectionCandidate(b0, 0.9f), DetectionCandidate(b0, 0.35f),
                                         DetectionCandidate(b0, 0.4f)}}
                                },
                                resolution);
  auto previous_detections = std::map<int, DetectionCandidates>();
  auto parser = CandidateParserFromSeparateTensors(resolution, true);
  auto expected_candidates = std::map<int, DetectionCandidates>({
                                                                    {0, {DetectionCandidate(b0, 0.9f)}}
                                                                });

// when:
  auto parsed_candidates = parser.parse(*tensors.boxes, *tensors.classes, *tensors.scores, settings, previous_detections);

// then:
  EXPECT_EQ(parsed_candidates, expected_candidates);
}

TEST_F(CandidateParserConfidenceEnhancementTests, BlankHistorySomeAboveThresholdMultipleClasses) {
// given:
  auto tensors = create_tensors({
                                    {0, {DetectionCandidate(b0, 0.9f), DetectionCandidate(b0, 0.35f),
                                         DetectionCandidate(b0, 0.4f)}},
                                    {1, {DetectionCandidate(b0, 0.9f), DetectionCandidate(b0, 0.35f),
                                         DetectionCandidate(b0, 0.4f)}},
                                    {2, {DetectionCandidate(b0, 0.9f), DetectionCandidate(b0, 0.35f),
                                         DetectionCandidate(b0, 0.4f)}}
                                },
                                resolution);
  auto previous_detections = std::map<int, DetectionCandidates>();
  auto parser = CandidateParserFromSeparateTensors(resolution, true);
  auto expected_candidates = std::map<int, DetectionCandidates>({
                                                                    {0, {DetectionCandidate(b0, 0.9f)}},
                                                                    {1, {DetectionCandidate(b0, 0.9f)}}
                                                                });

// when:
  auto parsed_candidates = parser.parse(*tensors.boxes, *tensors.classes, *tensors.scores, settings, previous_detections);

// then:
  EXPECT_EQ(parsed_candidates, expected_candidates);
}

/**
 * new detection and any entity from history IoU == 0.0f
 */
TEST_F(CandidateParserConfidenceEnhancementTests, WithHistoryMeetsThresgoldByItself) {
// given:
  auto tensors = create_tensors({
                                    {0, {DetectionCandidate(b0, 0.9f), DetectionCandidate(b0, 0.35f),
                                         DetectionCandidate(b0, 0.4f)}}
                                },
                                resolution);
  auto previous_detections = std::map<int, DetectionCandidates>({
                                                                    {0, {DetectionCandidate(b1, 0.9f)}}
                                                                });
  auto parser = CandidateParserFromSeparateTensors(resolution, true);
  auto expected_candidates = std::map<int, DetectionCandidates>({
                                                                    {0, {DetectionCandidate(b0, 0.9f)}}
                                                                });

// when:
  auto parsed_candidates = parser.parse(*tensors.boxes, *tensors.classes, *tensors.scores, settings, previous_detections);

// then:
  EXPECT_EQ(parsed_candidates, expected_candidates);
}

/**
 * Detection candidate & from history have IoU that is above action threshold
 */
TEST_F(CandidateParserConfidenceEnhancementTests, FilledHistoryConfidenceShouldStay) {
// given:
  auto tensors = create_tensors({
                                    {0, {DetectionCandidate(b0, 0.85f)}}
                                },
                                resolution);
  auto previous_detections = std::map<int, DetectionCandidates>({
                                                                    {0, {DetectionCandidate(b3, 1.0f)}}
                                                                });
  auto parser = CandidateParserFromSeparateTensors(resolution, true);
  auto expected_candidates = std::map<int, DetectionCandidates>({
                                                                    {0, {DetectionCandidate(b0, 0.85f)}}
                                                                });

// when:
  auto parsed_candidates = parser.parse(*tensors.boxes, *tensors.classes, *tensors.scores, settings, previous_detections);

// then:
  EXPECT_EQ(parsed_candidates, expected_candidates);
}

TEST_F(CandidateParserConfidenceEnhancementTests, FilledHistoryConfidenceShouldBeBoosted) {
// given:
  auto tensors = create_tensors({
                                    {0, {DetectionCandidate(b0, 0.55f)}}
                                },
                                resolution);
  auto previous_detections = std::map<int, DetectionCandidates>({
                                                                    {0, {DetectionCandidate(b3, 1.0f)}}
                                                                });
  auto parser = CandidateParserFromSeparateTensors(resolution, true);
  auto expected_candidates = std::map<int, DetectionCandidates>({
                                                                    {0, {DetectionCandidate(b0, 0.95f * 1.0f + (1.0f - 0.95f) * 0.55f)}}
                                                                });

// when:
  auto parsed_candidates = parser.parse(*tensors.boxes, *tensors.classes, *tensors.scores, settings, previous_detections);

// then:
  EXPECT_EQ(parsed_candidates, expected_candidates);
}

TEST_F(CandidateParserConfidenceEnhancementTests, FilledHistoryMismatchedClasses) {
// given:
  auto tensors = create_tensors({
                                    {0, {DetectionCandidate(b0, 0.55f)}}
                                },
                                resolution);
  auto previous_detections = std::map<int, DetectionCandidates>({
                                                                    {1, {DetectionCandidate(b3, 1.0f)}}
                                                                });
  auto parser = CandidateParserFromSeparateTensors(resolution, true);
  auto expected_candidates = std::map<int, DetectionCandidates>();

// when:
  auto parsed_candidates = parser.parse(*tensors.boxes, *tensors.classes, *tensors.scores, settings, previous_detections);

// then:
  EXPECT_EQ(parsed_candidates, expected_candidates);
}

}
