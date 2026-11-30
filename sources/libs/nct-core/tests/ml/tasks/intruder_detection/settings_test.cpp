#include <gtest/gtest.h>

#include "nct_settings/analytics/intruderdetection.hpp"
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct IntruderDetectionSettingsParameters {
  std::string json_path;
  IntruderDetectionSettings expected;
};

class IntruderDetectionSettingsTest : public ::testing::TestWithParam<IntruderDetectionSettingsParameters> {
 protected:
  IntruderDetectionSettingsSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/intruder_detection/settings"};
};

TEST_P(IntruderDetectionSettingsTest, IntruderDetectionSettingsTest) {
  //  given:
  const auto& params = GetParam();
  const auto json_content = Filesystem::read_string(path_resolver_.resolve(params.json_path));
  const auto& expected = params.expected;

  //  when:
  auto serialized = serializer_.to_json_string(expected);
  auto deserialized = serializer_.from_json_string(json_content);

  // then:
  EXPECT_EQ(deserialized, expected);
  EXPECT_EQ(nlohmann::json::parse(json_content), nlohmann::json::parse(serialized));
}

INSTANTIATE_TEST_SUITE_P(
    IntruderDetectionSettingsTest, IntruderDetectionSettingsTest,
    ::testing::Values(
        IntruderDetectionSettingsParameters{"without_any_zone.json", IntruderDetectionSettings{0.5f, MultiPolygon()}},
        IntruderDetectionSettingsParameters{
            "with_single_zone.json",
            IntruderDetectionSettings{0.75f, MultiPolygon({Polygon({RelativePoint(0.0, 0.0), RelativePoint(0.25, 0.25),
                                                                    RelativePoint(0.5, 0.5)})})}},
        IntruderDetectionSettingsParameters{
            "with_2_zones.json",
            IntruderDetectionSettings{
                0.5f,
                MultiPolygon({Polygon({RelativePoint(0.0, 0.0), RelativePoint(0.25, 0.25), RelativePoint(0.5, 0.5)}),
                              Polygon({RelativePoint(0.25, 0.25), RelativePoint(0.5, 0.5), RelativePoint(0.0, 0.0),
                                       RelativePoint(1.0, 1.0)})})}}));
}