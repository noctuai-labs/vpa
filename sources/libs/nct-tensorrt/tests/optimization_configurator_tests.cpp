#include <gtest/gtest.h>
#include <nct_tensorrt/optimization_configurator.hpp>
#include <nct_tensorrt/dynamic_profile_selector.hpp>
#include "../src/logger.h"

namespace nct::ml::tensorrt {

bool operator==(const nvinfer1::Dims &lhs, const nvinfer1::Dims &rhs) {
  if (rhs.nbDims != lhs.nbDims) return false; // NOLINT
  for (auto i = 0; i < lhs.nbDims; i++) { // NOLINT
    if (rhs.d[i] != lhs.d[i]) return false; // NOLINT
  }
  return true;
}

class OptimizationConfiguratorTests : public ::testing::Test {
 protected:
  static auto create_test_settings(const settings::TensorShape &input_shape,
                                   const std::vector<settings::OptimizationProfile> optimization_profiles) {
    return settings::Model(
        "testModelName",
        "mocked/path.onnx",
        "1.2.3",
        "input_tensor",
        nct::Resolution(input_shape[2], input_shape[1]),
        settings::ModelPrecision::FP16,
        {
            {"input_tensor", input_shape}
        },
        optimization_profiles
    );
  }

  static auto get_builder() {
    return std::unique_ptr<nvinfer1::IBuilder>(nvinfer1::createInferBuilder(nct::gLogger.getTRTLogger()));
  }
};

TEST(nvinferDimsComparisonTest, Check) {
  EXPECT_TRUE(nvinfer1::Dims4(1, 2, 3, 4) == nvinfer1::Dims4(1, 2, 3, 4));
  EXPECT_FALSE(nvinfer1::Dims3(1, 2, 3) == nvinfer1::Dims3(2, 3, 4));
}

TEST_F(OptimizationConfiguratorTests, Check4DProfiles) {
  //  given
  auto model_settings = create_test_settings({-1, 100, 200, 3}, {settings::OptimizationProfile{1, 5, 10}});
  auto optimization_configurator = DynamicShapeConfigurator(model_settings);
  auto builder = get_builder();

  //  when:
  auto profiles = optimization_configurator.get(*builder);

  //  then:
  EXPECT_EQ(profiles.size(), 1);
  EXPECT_TRUE(profiles[0]->isValid());
}

TEST_F(OptimizationConfiguratorTests, CheckInvalidCreation) {
  EXPECT_THROW(
      auto optimization_configurator = DynamicShapeConfigurator(create_test_settings({1, 2, 3}, {})),
      nct::InvalidArgument);
}

TEST_F(OptimizationConfiguratorTests, CheckInputSizeCreation) {
//  given
  auto model_settings = create_test_settings({-1, 100, 200, 3}, {settings::OptimizationProfile{1, 5, 10}});
  auto optimization_configurator = DynamicShapeConfigurator(model_settings);
  auto builder = get_builder();

//  when:
  auto input_shapes_1 = optimization_configurator.get_input_dimensions(3);
  auto input_shapes_2 = optimization_configurator.get_input_dimensions(10);


  // then:
  EXPECT_EQ(input_shapes_1.size(), 1);
  EXPECT_TRUE(input_shapes_1.at(0) == nvinfer1::Dims4(3, 100, 200, 3));
  EXPECT_EQ(input_shapes_2.size(), 1);
  EXPECT_TRUE(input_shapes_2.at(0) == nvinfer1::Dims4(10, 100, 200, 3));
}

TEST_F(OptimizationConfiguratorTests, CheckProfileSelectionSingleProfile) {
//
  auto model_settings = create_test_settings({-1, 1}, {
      settings::OptimizationProfile({1, 1, 2})
  });
  auto profile_selector = DynamicProfileSelector(model_settings.optimization_profiles);

  EXPECT_EQ(profile_selector.get_profile_idx(1), 0);
  EXPECT_EQ(profile_selector.get_profile_idx(2), 0);
  EXPECT_THROW(auto idx = profile_selector.get_profile_idx(3), InvalidArgument);
}

TEST_F(OptimizationConfiguratorTests, CheckProfileSelectionMultipleProfiles) {
//
  auto model_settings = create_test_settings({-1, 1}, {
      settings::OptimizationProfile({1, 1, 2}),
      settings::OptimizationProfile({2, 4, 4})
  });
  auto profile_selector = DynamicProfileSelector(model_settings.optimization_profiles);

  EXPECT_EQ(profile_selector.get_profile_idx(1), 0);
  EXPECT_EQ(profile_selector.get_profile_idx(2), 0);
  EXPECT_EQ(profile_selector.get_profile_idx(3), 1);
  EXPECT_EQ(profile_selector.get_profile_idx(4), 1);
  EXPECT_THROW(auto idx = profile_selector.get_profile_idx(5), InvalidArgument);

}
}