#include <gtest/gtest.h>

#include <nct_core/ml/tasks/flareinspection.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct FlareInspectionTelemetryTestData {
  std::string path;
  FlareInspectionTelemetryItem telemetry_item;
};

class FlareInspectionTelemetrySerializationTest : public ::testing::TestWithParam<FlareInspectionTelemetryTestData> {
 protected:
  FlareInspectionTelemetryItemSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/flare_inspection/telemetry"};
};

TEST_P(FlareInspectionTelemetrySerializationTest, CheckSerialization) {
  const auto& params = GetParam();
  const auto json_content = Filesystem::read_string(path_resolver_.resolve(params.path));
  auto& expected = params.telemetry_item;

  auto serialized = serializer_.to_json_string(expected);

  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

namespace {
const auto BBOX = RelativeBox(0.f, 0.f, 1.f, 1.f);
const auto SETTINGS_NO_ZONES = FlareInspectionSettings{0.5f, 1.0f, {}};
const auto SETTINGS_2_ZONES = FlareInspectionSettings{0.5f, 1.0f, {{"id_1", BBOX}, {"id_2", BBOX}}};
}

INSTANTIATE_TEST_SUITE_P(FallDetectionTelemetrySerializationTest, FlareInspectionTelemetrySerializationTest,
                         ::testing::Values(FlareInspectionTelemetryTestData{
                             "empty.json",
                             FlareInspectionTelemetryItem{FlareInspectionTelemetry{}, SETTINGS_NO_ZONES}}));

TEST_F(FlareInspectionTelemetrySerializationTest, TelemetryFireAndSmokeDetectedSerialization) {
  //  given:
  const auto json_content =
      Filesystem::read_string(path_resolver_.resolve("two_zones_with_fire_and_smoke_detections.json"));

  const FlareDetectionResult first_roi_fire{DetectionStatus::DETECTED, 1.0,
                                            RelativeBox{Point(0.0f, 0.0f), Point(0.50f, 0.50f)}};
  const FlareDetectionResult first_roi_smoke{DetectionStatus::DETECTED, 1.0,
                                             RelativeBox{Point(0.50f, 0.50f), Point(1.0f, 1.0f)}};
  FlareInspectionTelemetry::value_type first_roi_data{"id_1", first_roi_fire, first_roi_smoke};

  const FlareDetectionResult second_roi_fire{DetectionStatus::DETECTED, 1.0,
                                             RelativeBox{Point(0.0f, 0.0f), Point(0.50f, 0.50f)}};
  const FlareDetectionResult second_roi_smoke{DetectionStatus::DETECTED, 1.0,
                                              RelativeBox{Point(0.50f, 0.50f), Point(1.0f, 1.0f)}};
  FlareInspectionTelemetry::value_type second_roi_data{"id_2", second_roi_fire, second_roi_smoke};

  FlareInspectionTelemetry telemetry_value{first_roi_data, second_roi_data};

  FlareInspectionTelemetryItem expected{telemetry_value, SETTINGS_2_ZONES};

  //  when:
  auto serialized = serializer_.to_json_string(expected);

  //  then:
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

TEST_F(FlareInspectionTelemetrySerializationTest, TelemetryFireAndSmokeNotDetectedSerialization) {
  //  given:
  const auto json_content =
      Filesystem::read_string(path_resolver_.resolve("two_zones_without_fire_or_smoke_detections.json"));

  const FlareDetectionResult first_roi_fire{DetectionStatus::DETECTED, 1.0,
                                            RelativeBox{Point(0.0f, 0.0f), Point(0.50f, 0.50f)}};
  const FlareDetectionResult first_roi_smoke{DetectionStatus::NOT_DETECTED, 0.0};
  FlareInspectionTelemetry::value_type first_roi_data{"id_1", first_roi_fire, first_roi_smoke};

  const FlareDetectionResult second_roi_fire{DetectionStatus::NOT_DETECTED, 0.0};
  const FlareDetectionResult second_roi_smoke{DetectionStatus::DETECTED, 1.0,
                                              RelativeBox{Point(0.50f, 0.50f), Point(1.0f, 1.0f)}};
  FlareInspectionTelemetry::value_type second_roi_data{"id_2", second_roi_fire, second_roi_smoke};
  FlareInspectionTelemetryItem expected{FlareInspectionTelemetry{first_roi_data, second_roi_data}, SETTINGS_2_ZONES};

  //  when:
  auto serialized = serializer_.to_json_string(expected);

  //  then:
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}
}