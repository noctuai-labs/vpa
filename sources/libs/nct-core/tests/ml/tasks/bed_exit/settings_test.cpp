#include <gtest/gtest.h>

#include <nct_core/ml/tasks/bed_exit.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

#include "../zones.hpp"

namespace nct::ml {

struct BedExitSettingsTestParams {
  std::string json_path;
  BedExitSettings expected;
};

class BedExitSettingsSerializerTests : public ::testing::TestWithParam<BedExitSettingsTestParams> {
 protected:
  BedExitSettingsSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/bed_exit/settings"};
};

TEST_P(BedExitSettingsSerializerTests, BedExitSettingsSerializerTests) {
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
    PPESettingsSerializerTests, BedExitSettingsSerializerTests,
    ::testing::Values(
        BedExitSettingsTestParams{"without_any_zone.json", BedExitSettings{0.0f, 0.5f, 1.0f}},
        BedExitSettingsTestParams{"with_single_exclusion_zone.json",
                                  BedExitSettings{0.0f, 0.5f, 1.0f, MultiPolygon({first_zone})}},
        BedExitSettingsTestParams{"with_2_exclusion_zones.json",
                                  BedExitSettings{0.0f, 0.5f, 1.0f, MultiPolygon({first_zone, second_zone})}},
        BedExitSettingsTestParams{"with_single_inclusion_zone.json",
                                  BedExitSettings{0.0f, 0.5f, 1.0f, std::nullopt, MultiPolygon({first_zone})}},
        BedExitSettingsTestParams{
            "with_2_inclusion_zones.json",
            BedExitSettings{0.0f, 0.5f, 1.0f, std::nullopt, MultiPolygon({first_zone, second_zone})}},
        BedExitSettingsTestParams{"with_both_zones.json", BedExitSettings{0.0f, 0.5f, 1.0f, MultiPolygon({second_zone}),
                                                                          MultiPolygon({first_zone})}}));
}