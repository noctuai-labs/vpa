#include <gtest/gtest.h>
#include <nct_settings/analytics/model.hpp>
#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::settings {

struct ModelSettingsSerializationParams {
  std::string json_path;
  Model expected;
};

class ModelSettingsSerializationTest : public ::testing::TestWithParam<ModelSettingsSerializationParams> {
 public:
  ModelSettingsSerializer serializer_;
  test::AssetPathResolver path_resolver_;
};

TEST_P(ModelSettingsSerializationTest, ModelSettingsSerializationTest) {
  //  given:
  const auto& params = GetParam();
  auto json_content = Filesystem::read_string(path_resolver_.resolve(params.json_path));
  auto expected = params.expected;

  //  when:
  auto serialzied = serializer_.to_json_string(expected);
  auto deserialized = serializer_.from_json_string(json_content);

  // then:
  EXPECT_EQ(deserialized, expected);
  EXPECT_EQ(nlohmann::json::parse(json_content), nlohmann::json::parse(serialzied));
}

INSTANTIATE_TEST_SUITE_P(
    ModelSettingsSerializationTest, ModelSettingsSerializationTest,
    ::testing::Values(
        ModelSettingsSerializationParams{"model_settings/without_optimization_profiles.json",
                                         Model("testModel", "some/path/to/file.onnx", "3", "input", Resolution(3, 2),
                                               ModelPrecision::FP32, {{"input", {3, 2, 3, 100}}})},
        ModelSettingsSerializationParams{
            "model_settings/with_single_optimization_profile.json",
            Model("testModel", "some/path/to/file.onnx", "3", "input", Resolution(3, 2), ModelPrecision::FP16,
                  {{"input", {-1, 2, 3, 100}}}, {OptimizationProfile{1, 2, 3}})},
        ModelSettingsSerializationParams{
            "model_settings/with_multiple_optimization_profiles.json",
            Model("testModel", "some/path/to/file.onnx", "3", "input", Resolution(3, 2), ModelPrecision::FP16,
                  {{"input", {-1, 2, 3, 100}}}, {OptimizationProfile{1, 2, 3}, OptimizationProfile{3, 6, 9}})}

        ));
}