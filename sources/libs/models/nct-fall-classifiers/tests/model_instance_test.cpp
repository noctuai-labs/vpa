#include <gtest/gtest.h>

#include <nct_fall_classifiers/fall_model_factories.hpp>

namespace nct::ml::fall_detection {

class ModelInstanceTest : public ::testing::TestWithParam<std::string> {
 protected:
  CUDAParameters cuda_parameters_ = CUDAParameters(0);
};

TEST_P(ModelInstanceTest, CheckIfLoads) {
//  given:
  auto variant = GetParam();

  EXPECT_NO_THROW(
      auto model_runner = FallClassifierModelRunnerFactory::create(cuda_parameters_, variant);
  );
}

INSTANTIATE_TEST_SUITE_P(
    FallModelInstanceTest,
    ModelInstanceTest,
    testing::Values(
        "Standard",
        "Default",
        "Hospital"
    ));
}