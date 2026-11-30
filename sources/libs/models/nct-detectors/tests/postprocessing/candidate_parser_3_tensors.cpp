#include <nct_detectors/postprocessing/candidate_parser.hpp>
#include <gtest/gtest.h>
#include <nct_core/ml/tensor.hpp>

namespace nct::ml {

namespace {
constexpr size_t model_output_len = 3;
constexpr size_t coordinates_number = 4;
constexpr std::array<float, model_output_len * coordinates_number> relative_coordinates{
    0.02, 0.01, 0.04, 0.03, 0.06, 0.05, 0.08, 0.07, 0.10, 0.09, 0.12, 0.11,
};
constexpr std::array<float, model_output_len * coordinates_number> absolute_coordinates{20, 10, 40,  30, 60,  50,
                                                                                        80, 70, 100, 90, 120, 110};
};

struct CandidateParserParameters {
  bool scale{};
  float detection_threshold{};
  Resolution detector_resolution{};
  std::array<int, 3> classes{};
  std::array<float, 3> scores{};
  std::array<float, model_output_len * coordinates_number> boxes{};
  CandidatesByClassID expected_result{};
  std::array<int, 3> settings_classes = classes;
};

void expect_relative_bbox_equal(const RelativeBox& result, const RelativeBox& expected) {
  EXPECT_NEAR(result.x1, expected.x1, 0.0001);
  EXPECT_NEAR(result.y1, expected.y1, 0.0001);
  EXPECT_NEAR(result.x2, expected.x2, 0.0001);
  EXPECT_NEAR(result.y2, expected.y2, 0.0001);
}

void expect_candidates_equal(const CandidatesByClassID& result, const CandidatesByClassID& expected) {
  if (result.size() != expected.size()) {
    FAIL();
  }

  for (const auto& [class_id, detections] : result) {
    const DetectedObjects& expected_detections = expected.at(class_id);

    for (int idx = 0; idx < detections.size(); ++idx) {
      const DetectedObject& result_detection = detections[idx];
      const DetectedObject& expected_detection = expected_detections[idx];

      std::cout << "Comparing:\n" << result_detection << "\nand\n" << expected_detection << "\n\n";

      EXPECT_EQ(result_detection.label, expected_detection.label);
      EXPECT_EQ(result_detection.confidence, expected_detection.confidence);
      EXPECT_EQ(result_detection.absolute_box, expected_detection.absolute_box);
      expect_relative_bbox_equal(result_detection.relative_box, expected_detection.relative_box);
    }
  }
}

class CandidateParser3OutputTensors : public ::testing::TestWithParam<CandidateParserParameters> {
 public:
  void SetUp() override { boxes_.set_cpu(GetParam().boxes.data()); }

 protected:
  template <typename T, T N>
  std::unordered_set<ObjectLabel> create_class_labels(std::array<int, N> class_ids) {
    std::unordered_set<ObjectLabel> class_labels(class_ids.size());

    for (const int id : class_ids) {
      class_labels.insert(label_mapper_obj_.get_object_class(id));
    }

    return class_labels;
  };

  Tensor2D<float> boxes_{Tensor2D<float>(model_output_len, coordinates_number)};
  std::unique_ptr<LabelMapper> label_mapper_{LabelMapper::create(LabelMapperVariant::COCO80)};
  LabelMapper label_mapper_obj_ = *(label_mapper_.get());
};

TEST_P(CandidateParser3OutputTensors, CheckParsing) {
  // Given:
  auto classes_tensor = Tensor1D<int>(3);
  classes_tensor.set_cpu(GetParam().classes.data());
  auto scores_tensor = Tensor1D<float>(3);
  scores_tensor.set_cpu(GetParam().scores.data());

  // When:
  auto candidate_parser =
      CandidateParserFromSeparateTensors(std::move(label_mapper_), GetParam().detector_resolution, GetParam().scale);
  auto result = candidate_parser.parse(
      boxes_, classes_tensor, scores_tensor,
      CandidateParserSettings{GetParam().detection_threshold, create_class_labels(GetParam().settings_classes)});

  // Then:
  expect_candidates_equal(result, GetParam().expected_result);
}

INSTANTIATE_TEST_SUITE_P(
    ParseWithScale, CandidateParser3OutputTensors,
    testing::Values(
        // single class all above confidence
        CandidateParserParameters{
            true,
            0.5,
            Resolution(1000, 1000),
            {0, 0, 0},
            {0.99f, 0.98f, 0.97f},
            relative_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.99f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)},
                                                    {ObjectLabel::PERSON, 0.98f, AbsoluteBox(50, 60, 70, 80),
                                                     RelativeBox(0.05, 0.06, 0.07, 0.08)},
                                                    {ObjectLabel::PERSON, 0.97f, AbsoluteBox(90, 100, 110, 120),
                                                     RelativeBox(0.09, 0.10, 0.11, 0.12)}}}}},
        // single class all below confidence
        CandidateParserParameters{true,
                                  0.6,
                                  Resolution(1000, 1000),
                                  {0, 0, 0},
                                  {0.10f, 0.12f, 0.13f},
                                  relative_coordinates,
                                  CandidatesByClassID{}},
        // multiple class all above confidence
        CandidateParserParameters{
            true,
            0.5,
            Resolution(1000, 1000),
            {0, 1, 2},
            {0.99f, 0.98f, 0.97f},
            relative_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.99f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)}}},
                                {1, DetectedObjects{{ObjectLabel::BICYCLE, 0.98f, AbsoluteBox(50, 60, 70, 80),
                                                     RelativeBox(0.05, 0.06, 0.07, 0.08)}}},
                                {2, DetectedObjects{{ObjectLabel::CAR, 0.97f, AbsoluteBox(90, 100, 110, 120),
                                                     RelativeBox(0.09, 0.10, 0.11, 0.12)}}}}},
        // multiple class all above confidence - 2nd scenario
        CandidateParserParameters{
            true,
            0.5,
            Resolution(1000, 1000),
            {0, 0, 2},
            {0.99f, 0.98f, 0.97f},
            relative_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.99f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)},
                                                    {ObjectLabel::PERSON, 0.98f, AbsoluteBox(50, 60, 70, 80),
                                                     RelativeBox(0.05, 0.06, 0.07, 0.08)}}},
                                {2, DetectedObjects{{ObjectLabel::CAR, 0.97f, AbsoluteBox(90, 100, 110, 120),
                                                     RelativeBox(0.09, 0.10, 0.11, 0.12)}}}}},
        // multiple class all above confidence but not matching labels
        CandidateParserParameters{true,
                                  0.5,
                                  Resolution(1000, 1000),
                                  {0, 0, 2},
                                  {0.99f, 0.98f, 0.97f},
                                  relative_coordinates,
                                  CandidatesByClassID{},
                                  {3, 4, 5}},
        // single class some below confidence
        CandidateParserParameters{
            true,
            0.8,
            Resolution(1000, 1000),
            {0, 0, 0},
            {0.99f, 0.3f, 0.97f},
            relative_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.99f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)},
                                                    {ObjectLabel::PERSON, 0.97f, AbsoluteBox(90, 100, 110, 120),
                                                     RelativeBox(0.09, 0.10, 0.11, 0.12)}}}}},
        // single class some below confidence - different resolution
        CandidateParserParameters{
            true,
            0.8,
            Resolution(300, 400),
            {0, 0, 0},
            {0.80f, 0.3f, 0.79f},
            relative_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.80f, AbsoluteBox(3, 8, 9, 16),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)}}}}}

        ));

INSTANTIATE_TEST_SUITE_P(
    ParseWithoutScale, CandidateParser3OutputTensors,
    testing::Values(
        // single class all above confidence
        CandidateParserParameters{
            false,
            0.5,
            Resolution(1000, 1000),
            {0, 0, 0},
            {0.99f, 0.98f, 0.97f},
            absolute_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.99f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)},
                                                    {ObjectLabel::PERSON, 0.98f, AbsoluteBox(50, 60, 70, 80),
                                                     RelativeBox(0.05, 0.06, 0.07, 0.08)},
                                                    {ObjectLabel::PERSON, 0.97f, AbsoluteBox(90, 100, 110, 120),
                                                     RelativeBox(0.09, 0.10, 0.11, 0.12)}}}}},
        // single class all below confidence
        CandidateParserParameters{false,
                                  0.6,
                                  Resolution(1000, 1000),
                                  {0, 0, 0},
                                  {0.10f, 0.12f, 0.13f},
                                  absolute_coordinates,
                                  CandidatesByClassID{}},
        // multiple class all above confidence
        CandidateParserParameters{
            false,
            0.5,
            Resolution(1000, 1000),
            {0, 1, 2},
            {0.99f, 0.98f, 0.97f},
            absolute_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.99f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)}}},
                                {1, DetectedObjects{{ObjectLabel::BICYCLE, 0.98f, AbsoluteBox(50, 60, 70, 80),
                                                     RelativeBox(0.05, 0.06, 0.07, 0.08)}}},
                                {2, DetectedObjects{{ObjectLabel::CAR, 0.97f, AbsoluteBox(90, 100, 110, 120),
                                                     RelativeBox(0.09, 0.10, 0.11, 0.12)}}}}},
        // multiple class all above confidence - 2nd scenario
        CandidateParserParameters{
            false,
            0.5,
            Resolution(1000, 1000),
            {0, 0, 2},
            {0.99f, 0.98f, 0.97f},
            absolute_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.99f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)},
                                                    {ObjectLabel::PERSON, 0.98f, AbsoluteBox(50, 60, 70, 80),
                                                     RelativeBox(0.05, 0.06, 0.07, 0.08)}}},
                                {2, DetectedObjects{{ObjectLabel::CAR, 0.97f, AbsoluteBox(90, 100, 110, 120),
                                                     RelativeBox(0.09, 0.10, 0.11, 0.12)}}}}},
        // multiple class all above confidence but not matching labels
        CandidateParserParameters{false,
                                  0.5,
                                  Resolution(1000, 1000),
                                  {0, 0, 2},
                                  {0.99f, 0.98f, 0.97f},
                                  absolute_coordinates,
                                  CandidatesByClassID{},
                                  {3, 4, 5}},
        // single class some below confidence
        CandidateParserParameters{
            false,
            0.8,
            Resolution(1000, 1000),
            {0, 0, 0},
            {0.99f, 0.3f, 0.97f},
            absolute_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.99f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.01, 0.02, 0.03, 0.04)},
                                                    {ObjectLabel::PERSON, 0.97f, AbsoluteBox(90, 100, 110, 120),
                                                     RelativeBox(0.09, 0.10, 0.11, 0.12)}}}}},
        // single class some below confidence - different resolution
        CandidateParserParameters{
            false,
            0.8,
            Resolution(300, 400),
            {0, 0, 0},
            {0.80f, 0.3f, 0.79f},
            //
            //            {40, 30, 80, 60, 40, 30, 80, 60, 40, 30, 80, 60},
            absolute_coordinates,
            CandidatesByClassID{{0, DetectedObjects{{ObjectLabel::PERSON, 0.80f, AbsoluteBox(10, 20, 30, 40),
                                                     RelativeBox(0.0333333f, 0.05f, 0.10f, 0.10f)}}}}}

        ));
}