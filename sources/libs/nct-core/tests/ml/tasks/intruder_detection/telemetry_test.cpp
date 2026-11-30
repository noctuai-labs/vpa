#include <gtest/gtest.h>

#include <nct_core/ml/tasks/intruderdetection.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct IntruderDetectionTelemetryTestData {
  std::string path;
  IntruderDetectionTelemetry telemetry;
};

class IntruderDetectionTelemetryValueSerializationTest
    : public ::testing::TestWithParam<IntruderDetectionTelemetryTestData> {
 protected:
  IntruderDetectionTelemetryValueSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/intruder_detection/telemetry"};
};

TEST_P(IntruderDetectionTelemetryValueSerializationTest, CheckSerialization) {
  //  given:
  const auto& params = GetParam();
  const auto json_content = Filesystem::read_string(path_resolver_.resolve(params.path));
  const auto& expected_telemetry = params.telemetry;

  //  when:
  auto serialized = serializer_.to_json_string(expected_telemetry);
  auto deserialized = serializer_.from_json_string(json_content);

  // then:
  EXPECT_EQ(deserialized, expected_telemetry);
  EXPECT_EQ(nlohmann::json::parse(json_content), nlohmann::json::parse(serialized));
}

INSTANTIATE_TEST_SUITE_P(
    SerializationTest, IntruderDetectionTelemetryValueSerializationTest,
    ::testing::Values(
        IntruderDetectionTelemetryTestData{"empty.json", IntruderDetectionTelemetry{}},
        IntruderDetectionTelemetryTestData{
            "intruders_without_others.json",
            IntruderDetectionTelemetry{{IntruderDetectionResult{0.25, RelativeBox(0.25, 0.25, 0.75, 0.75)},
                                        IntruderDetectionResult{0.50, RelativeBox(0.50, 0.50, 0.75, 0.75)},
                                        IntruderDetectionResult{1.0, RelativeBox(0.75, 0.75, 1.0, 1.0)}},
                                       {}}},
        IntruderDetectionTelemetryTestData{
            "others_without_intruders.json",
            IntruderDetectionTelemetry{{},
                                       {IntruderDetectionResult{0.25, RelativeBox(0.25, 0.25, 0.75, 0.75)},
                                        IntruderDetectionResult{0.50, RelativeBox(0.50, 0.50, 0.75, 0.75)},
                                        IntruderDetectionResult{1.0, RelativeBox(0.75, 0.75, 1.0, 1.0)}}}},
        IntruderDetectionTelemetryTestData{
            "intruders_and_others.json",
            IntruderDetectionTelemetry{{IntruderDetectionResult{0.25, RelativeBox(0.25, 0.25, 0.75, 0.75)},
                                        IntruderDetectionResult{0.50, RelativeBox(0.50, 0.50, 0.75, 0.75)}},
                                       {IntruderDetectionResult{0.50, RelativeBox(0.75, 0.75, 1.0, 1.0)},
                                        IntruderDetectionResult{1.0, RelativeBox(0.0, 0.0, 0.125, 0.125)}}}}));

}
