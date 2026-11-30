#include <gtest/gtest.h>

#include <nct_core/ml/tasks/firesmoke.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

#include "../zones.hpp"

namespace nct::ml {

struct FireSmokeSettingsTestParams {
  std::string json_path;
  FireSmokeSettings expected;
};

class FireSmokeSettingsSerializerTests : public ::testing::TestWithParam<FireSmokeSettingsTestParams> {
 protected:
  FireSmokeSettingsSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/fire_smoke/settings"};
};

TEST_F(FireSmokeSettingsSerializerTests, FireSmokeWithoutROIDefinedHasDefaultValue) {
  auto json_content = Filesystem::read_string(path_resolver_.resolve("without_roi_defined.json"));
  auto expected = FireSmokeSettings{0.5f, 1.0f, ConstRatioROIRect(RelativePoint(0.f, 0.f), RelativePoint(1.f, 1.f))};

  auto deserialized = serializer_.from_json_string(json_content);

  EXPECT_EQ(deserialized, expected);
}

TEST_P(FireSmokeSettingsSerializerTests, FireSmokeSettingsSerializerTests) {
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

INSTANTIATE_TEST_SUITE_P(FireSmokeSettingsSerializerTests, FireSmokeSettingsSerializerTests,
                         ::testing::Values(FireSmokeSettingsTestParams{
                             "with_roi_defined.json",
                             FireSmokeSettings{
                                 0.5f, 1.0f, ConstRatioROIRect(RelativePoint(0.f, 0.f), RelativePoint(0.5f, 0.5f))}}));
}