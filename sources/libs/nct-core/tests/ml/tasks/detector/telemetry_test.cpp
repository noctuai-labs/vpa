#include <gtest/gtest.h>

#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct DetectorTelemetryTestData {
  std::string path;
  DetectorTelemetryItem telemetry_item;
};

class DetectorTelemetrySerializationTest : public ::testing::TestWithParam<DetectorTelemetryTestData> {
 protected:
  DetectorTelemetryItemSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/detector/telemetry"};
};

TEST_P(DetectorTelemetrySerializationTest, CheckSerializationDeserialization) {
  const auto& params = GetParam();
  const auto json_content = Filesystem::read_string(path_resolver_.resolve(params.path));
  auto& expected = params.telemetry_item;

  auto deserialized = serializer_.from_json_string(json_content);
  auto serialized = serializer_.to_json_string(expected);

  EXPECT_EQ(expected, deserialized);
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

namespace {
const AbsoluteBox ABSOLUTE_BBOX(0, 0, 1920, 1080);
const RelativeBox RELATIVE_BBOX(0.f, 0.f, 1.f, 1.f);
}

INSTANTIATE_TEST_SUITE_P(
    DetectorTelemetrySerializationTest, DetectorTelemetrySerializationTest,
    ::testing::Values(
        DetectorTelemetryTestData{
            "empty.json", DetectorTelemetryItem{DetectorTelemetry{}, DetectorSettings{0.5f, {ObjectLabel::PERSON}}}},
        DetectorTelemetryTestData{
            "single_person.json",
            DetectorTelemetryItem{
                DetectorTelemetry{{{DetectedObject{1, ObjectLabel::PERSON, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX}}}},
                DetectorSettings{0.5f, {ObjectLabel::PERSON}}}},
        DetectorTelemetryTestData{
            "multiple_people.json",
            DetectorTelemetryItem{
                DetectorTelemetry{{{DetectedObject{1, ObjectLabel::PERSON, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX},
                                    DetectedObject{2, ObjectLabel::PERSON, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX}}}},
                DetectorSettings{0.5f, {ObjectLabel::PERSON}}}},
        DetectorTelemetryTestData{
            "different_object_classes.json",
            DetectorTelemetryItem{
                DetectorTelemetry{{{DetectedObject{1, ObjectLabel::PERSON, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX},
                                    DetectedObject{2, ObjectLabel::TRUCK, 1.0f, ABSOLUTE_BBOX, RELATIVE_BBOX}}}},
                DetectorSettings{0.5f, {ObjectLabel::PERSON, ObjectLabel::TRUCK}}}}));
}