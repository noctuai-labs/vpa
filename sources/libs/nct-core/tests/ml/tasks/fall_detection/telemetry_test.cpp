#include <gtest/gtest.h>
#include <nct_core/ml/tasks/fall_detection.hpp>

#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct FallDetectionTelemetryTestData {
  std::string path;
  FallDetectionTelemetryItem telemetry_item;
};

class FallDetectionTelemetrySerializationTest : public ::testing::TestWithParam<FallDetectionTelemetryTestData> {
 protected:
  FallDetectionTelemetryItemSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/fall_detection/telemetry"};
};

TEST_P(FallDetectionTelemetrySerializationTest, CheckSerializationDeserialization) {
  const auto& params = GetParam();
  const auto json_content = Filesystem::read_string(path_resolver_.resolve(params.path));
  auto& expected = params.telemetry_item;

  auto deserialized = serializer_.from_json_string(json_content);
  auto serialized = serializer_.to_json_string(expected);

  EXPECT_EQ(expected, deserialized);
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

namespace {
const RelativeBox RELATIVE_BBOX(0.f, 0.f, 1.f, 1.f);
const AbsoluteBox ABSOLUTE_BBOX(0, 0, 1920, 1080);
const FallDetectionSettings SETTINGS = {0.5f, 1.0f};
}

INSTANTIATE_TEST_SUITE_P(
    FallDetectionTelemetrySerializationTest, FallDetectionTelemetrySerializationTest,
    ::testing::Values(
        FallDetectionTelemetryTestData{"empty.json", FallDetectionTelemetryItem{FallDetectionTelemetry{{}}, SETTINGS}},
        FallDetectionTelemetryTestData{
            "single_person_fallen.json",
            FallDetectionTelemetryItem{FallDetectionTelemetry{{FallDetectionPerson{
                                           DetectedObject{1, ObjectLabel::PERSON, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX},
                                           PostureStatus::FALLEN, 1.0f}}},
                                       SETTINGS}},
        FallDetectionTelemetryTestData{
            "single_person_not_fallen.json",
            FallDetectionTelemetryItem{FallDetectionTelemetry{{FallDetectionPerson{
                                           DetectedObject{1, ObjectLabel::PERSON, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX},
                                           PostureStatus::NOT_FALLEN, 0.0f}}},
                                       SETTINGS}},
        FallDetectionTelemetryTestData{
            "multiple_different_people.json",
            FallDetectionTelemetryItem{
                FallDetectionTelemetry{
                    {FallDetectionPerson{DetectedObject{1, ObjectLabel::PERSON, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX},
                                         PostureStatus::FALLEN, 1.0f},
                     {FallDetectionPerson{DetectedObject{2, ObjectLabel::PERSON, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX},
                                          PostureStatus::NOT_FALLEN, 0.0f}}}},
                SETTINGS}}));
}