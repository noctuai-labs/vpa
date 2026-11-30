#include <gtest/gtest.h>
#include <nct_core/tests/assets.hpp>
#include <nct_opencv/frames/frames.hpp>
#include "nct_appearance_anomaly_classifier/model_runner_factory.hpp"

namespace nct::ml {
using nct::frames::opencv::BatchedFrames;
using nct::frames::opencv::Frame;
namespace settings = nct::settings;

class AppearanceAnomalyModelRunnerTests : public ::testing::Test {
 public:
  AppearanceAnomalyModelRunnerTests() :
      cuda_parameters(nct::CUDAParameters(0)),
      settings_reader(
          std::make_unique<settings::FileSettingsReader<settings::Model>>(
              std::make_unique<settings::JSONModelSerializer>()
          )
      ) {}
 protected:
  nct::CUDAParameters cuda_parameters;
  nct::test::AssetPathResolver path_resolver_;
  std::unique_ptr<settings::FileSettingsReader<settings::Model>> settings_reader;
};

TEST_F(AppearanceAnomalyModelRunnerTests, shouldReproducePythonResults) {
//  given

// higher tolerance - there are slight differences in Tensor's going into the model
// (this is surprising, as both Python and C++ approaches use OpenCV. I suspect that the resize on a GPU could be
// outputting slightly different results, compared to the one on the CPU (Python):
// https://github.com/opencv/opencv/issues/4728
// Still, I think it's safe to assume that the differences not greater than 2.5% are acceptable)
  float tolerance = 0.025f;

  auto batched_frames = BatchedFrames(
      {
          Frame(path_resolver_.resolve("54a654938734f527.jpg"),"frame_1"),
          Frame(path_resolver_.resolve("85f6a40a52617aeb.jpg"),"frame_2"),
      }
  );
  auto model_runner = AppearanceAnomalyModelRunnerFactory::get(
      settings_reader->read("/etc/noctuai/appearanceanomaly/model.json"),
      cuda_parameters
  );

  auto scores = model_runner->classify(batched_frames);

  // Values obtained by manually running the model in Python.
  // Check `assets/appearance_anomaly_compare_results.ipynb` for more details.
  EXPECT_NEAR(scores[0], 0.9207645654678345f, tolerance);
  EXPECT_NEAR(scores[1], 0.9179885387420654f, tolerance);

}
}