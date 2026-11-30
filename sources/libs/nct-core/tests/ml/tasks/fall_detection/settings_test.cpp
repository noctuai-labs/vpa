#include <gtest/gtest.h>

#include <nct_core/ml/tasks/fall_detection.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

#include "../zones.hpp"

namespace nct::ml {
struct FallDetectionSettingsTestParams {
  std::string json_path;
  FallDetectionSettings expected;
};

class FallDetectionSettingsSerializerTests : public ::testing::TestWithParam<FallDetectionSettingsTestParams> {
 protected:
  FallDetectionSettingsSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/fall_detection/settings"};
};

TEST_P(FallDetectionSettingsSerializerTests, FallDetectionSettingsSerializerTests) {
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
    FallDetectionSettingsSerializerTests, FallDetectionSettingsSerializerTests,
    ::testing::Values(
        FallDetectionSettingsTestParams{"without_any_zone.json", FallDetectionSettings{0.5f, 1.0f}},
        FallDetectionSettingsTestParams{"with_single_exclusion_zone.json",
                                        FallDetectionSettings{0.5f, 1.0f, MultiPolygon({first_zone})}},
        FallDetectionSettingsTestParams{"with_2_exclusion_zones.json",
                                        FallDetectionSettings{0.5f, 1.0f, MultiPolygon({first_zone, second_zone})}},
        FallDetectionSettingsTestParams{"with_single_inclusion_zone.json",
                                        FallDetectionSettings{0.5f, 1.0f, std::nullopt, MultiPolygon({first_zone})}},
        FallDetectionSettingsTestParams{
            "with_2_inclusion_zones.json",
            FallDetectionSettings{0.5f, 1.0f, std::nullopt, MultiPolygon({first_zone, second_zone})}},
        FallDetectionSettingsTestParams{
            "with_both_zones.json",
            FallDetectionSettings{0.5f, 1.0f, MultiPolygon({second_zone}), MultiPolygon({first_zone})}}));
}