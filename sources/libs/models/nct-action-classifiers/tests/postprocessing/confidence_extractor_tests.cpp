#include <gtest/gtest.h>
#include <nct_action_classifiers/postprocessing/confidence_extractor.hpp>

namespace nct::ml::har {

class HARConfidenceExtractorTests : public ::testing::Test {

};

TEST_F(HARConfidenceExtractorTests, CheckBatch1) {
//  given:
  auto confidences = std::array<float, 5>({1.49865, -1.78677, -1.56638, -1.05416, 3.55880});

  auto model_output = Tensor2D<float>(1, 5);
  model_output.set_cpu(confidences.data());

  auto expected_result = std::vector<ActionScores>(
      {
          ActionScores(0.0086427f, 0.87103f, 0.0051784f, 0.111f, 0.0041542f)
      });
  auto confidence_extractor = ConfidenceExtractor();

//  when:
  auto result = confidence_extractor.extract_scores(model_output, 1);

//  then:

  EXPECT_TRUE(ActionScores::are_close(result[0], expected_result[0], 0.00001f));
}

TEST_F(HARConfidenceExtractorTests, CheckBatch3) {
//  given:
  auto confidences = std::array<float, 15>(

      {1.49865, -1.78677, -1.56638, -1.05416, 3.55880,
       5.36135, -1.26502, -1.25452, -0.97432, -0.97139,
       1.71984, -1.82683, -1.52390, -0.09287, 2.07617}
  );

  auto model_output = Tensor2D<float>(3, 5);
  model_output.set_cpu(confidences.data());

  auto expected_result = std::vector<ActionScores>(
      {
          ActionScores(0.0086427f, 0.87103f, 0.0051784f, 0.111f, 0.0041542f),
          ActionScores(0.001761f, 0.0017662f, 0.0013307f, 0.99383f, 0.0013168f),
          ActionScores(0.061378f, 0.53705f, 0.014673f, 0.37606f, 0.010838f)
      });
  auto confidence_extractor = ConfidenceExtractor();

//  when:
  auto result = confidence_extractor.extract_scores(model_output, 3);

//  then:

  for (auto i = 0; i < 3; i++) {
    EXPECT_TRUE(ActionScores::are_close(result[i], expected_result[i], 0.00001f));
  }
}

}