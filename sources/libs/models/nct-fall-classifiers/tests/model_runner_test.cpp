#include <gtest/gtest.h>

#include <nct_fall_classifiers/fall_model_factories.hpp>
#include <nct_core/tests/assets.hpp>
#include <nct_opencv/frames/frames.hpp>

namespace nct::ml::fall_detection {

struct Observation {
  std::string path;
  FallScore expected_score;
};

struct TestCaseParams {
  std::string description;
  std::string variant;
  std::vector<Observation> observations;
  float tolerance;
};

class FallModelRunnerInferenceTests : public ::testing::TestWithParam<TestCaseParams> {
 protected:
  CUDAParameters cuda_parameters_ = CUDAParameters(0);
  test::AssetPathResolver path_resolver_;
};

TEST_P(FallModelRunnerInferenceTests, CheckInferenceOnFrameInputs) {
  auto params = GetParam();

//  given:
  auto model_runner = FallClassifierModelRunnerFactory::create(cuda_parameters_, params.variant);

  std::vector<frames::opencv::Frame> frames;
  std::transform(params.observations.begin(),
                 params.observations.end(),
                 std::back_inserter(frames),
                 [this](const Observation &observation) {
                   return frames::opencv::Frame(path_resolver_.resolve(observation.path),"test_frame");
                 });
  auto batched_frames = frames::opencv::BatchedFrames(std::move(frames));

//  when:
  auto scores = model_runner->classify(batched_frames);

//  then:
  ASSERT_EQ(batched_frames.get_frame_count(), scores.size());

  for (auto i = 0; i < scores.size(); i++) {
    EXPECT_NEAR(scores[i], params.observations[i].expected_score, params.tolerance);
  }
}

INSTANTIATE_TEST_SUITE_P(
    FallModelRunnerInferenceTests,
    FallModelRunnerInferenceTests,
    testing::Values(
        TestCaseParams{
            "Inference on batch of people - standard model - images preprocessed by model runner",
            "Standard",
            std::vector<Observation>{
                {"standard/fallen_1.jpg", 0.904133379459f},
                {"standard/fallen_2.jpg", 0.915297508240f},
                {"standard/fallen_3.jpg", 0.932025074959f},
                {"standard/fallen_4.jpg", 0.915300130844f},
                {"standard/not_fallen_1.jpg", 0.058406203985f},
                {"standard/not_fallen_2.jpg", 0.074015617371f},
                {"standard/not_fallen_3.jpg", 0.070665538311f},
                {"standard/not_fallen_4.jpg", 0.098479151726f}
            },
            0.008f
        },
        TestCaseParams{
            "Inference on batch of people - hospital model with the same data as the Standard one",
            "Hospital",
            std::vector<Observation>{
                {"standard/not_fallen_2.jpg", 0.069427f},
                {"standard/not_fallen_4.jpg", 0.066283f},
                {"standard/not_fallen_1.jpg", 0.064877f},
                {"standard/fallen_4.jpg", 0.937753f},
                {"standard/fallen_2.jpg", 0.922191f},
                {"standard/not_fallen_3.jpg", 0.070508f},
                {"standard/fallen_3.jpg", 0.943481f},
                {"standard/fallen_1.jpg", 0.923050f}
            },
            0.0045f
        },
        TestCaseParams{
            "Inference on batch of people - hospital model",
            "Hospital",
            std::vector<Observation>{
                {"hospitals/Cropped-Camera-02_001_005940_00.jpg", 0.081331f},
                {"hospitals/Lying-Camera-03_004_000745_00.jpg", 0.926734f},
                {"hospitals/Lying-Camera-03_004_000755_00.jpg", 0.922909f},
                {"hospitals/Standing-Walking-Camera-03_006 - sporo siedzenia_003190_00.jpg", 0.072165f}
            },
            0.0085f
        }
    )
);

}