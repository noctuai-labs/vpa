#include <gtest/gtest.h>

#include "nct_settings/analytics/flareinspection.hpp"
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct FlareInspectionSettingsTestParams {
  std::string json_path;
  FlareInspectionSettings expected;
};

class FlareInspectionSettingsTest : public ::testing::TestWithParam<FlareInspectionSettingsTestParams> {
 protected:
  FlareInspectionSettingsSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/flare_inspection/settings"};
};

TEST_P(FlareInspectionSettingsTest, FlareInspectionSettingsTest) {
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
    FlareInspectionSettingsTest, FlareInspectionSettingsTest,
    ::testing::Values(
        FlareInspectionSettingsTestParams{
            "with_2_zones.json",
            FlareInspectionSettings{0.5f,
                                    1.0f,
                                    {{"id_1", RelativeBox{RelativePoint(0.0, 0.0), RelativePoint(1.0, 1.0)}},
                                     {"id_2", RelativeBox{RelativePoint(0.0, 0.0), RelativePoint(1.0, 1.0)}}}}},
        FlareInspectionSettingsTestParams{"without_any_zone.json", FlareInspectionSettings{0.5f, 1.0f, {}}},
        FlareInspectionSettingsTestParams{
            "with_single_zone.json",
            FlareInspectionSettings{
                0.5f, 1.0f, {{"ENTIRE_FRAME_ID", RelativeBox{RelativePoint(0.0, 0.0), RelativePoint(1.0, 1.0)}}}}}));
}