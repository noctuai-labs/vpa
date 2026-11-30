#include <gtest/gtest.h>

#include <nct_core/ml/tasks/bed_exit.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct TestData {
  std::string path;
  BedExitTelemetryItem telemetry_item;
};

class BedExitTelemetrySerializationTest : public ::testing::TestWithParam<TestData> {
 protected:
  BedExitTelemetryItemSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/bed_exit/telemetry"};
};

TEST_P(BedExitTelemetrySerializationTest, CheckSerializationDeserialization) {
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
    BedExitTelemetrySerializationTest, BedExitTelemetrySerializationTest,
    ::testing::Values(
        TestData{"empty.json", BedExitTelemetryItem{BedExitTelemetry{{}, {}, {}}, BedExitSettings{0.f, 0.5f, 1.f}}},
        TestData{"single_bed.json",
                 BedExitTelemetryItem{
                     BedExitTelemetry{{DetectedObject{1, ObjectLabel::BED, 1.0, ABSOLUTE_BBOX, RELATIVE_BBOX}}, {}, {}},
                     BedExitSettings{0.f, 0.5f, 1.f}}},
        TestData{
            "single_person.json",
            BedExitTelemetryItem{
                BedExitTelemetry{{}, {DetectedObject{2, ObjectLabel::PERSON, 1.0, ABSOLUTE_BBOX, RELATIVE_BBOX}}, {}},
                BedExitSettings{0.f, 0.5f, 1.f}}},
        TestData{"single_head.json",
                 BedExitTelemetryItem{
                     BedExitTelemetry{
                         {}, {}, {DetectedObject{3, ObjectLabel::HUMAN_HEAD, 1.0, ABSOLUTE_BBOX, RELATIVE_BBOX}}},
                     BedExitSettings{0.f, 0.5f, 1.f}}},
        TestData{"all_detection_types.json",
                 BedExitTelemetryItem{
                     BedExitTelemetry{{DetectedObject{1, ObjectLabel::BED, 1.0, ABSOLUTE_BBOX, RELATIVE_BBOX}},
                                      {DetectedObject{2, ObjectLabel::PERSON, 1.0, ABSOLUTE_BBOX, RELATIVE_BBOX}},
                                      {DetectedObject{3, ObjectLabel::HUMAN_HEAD, 1.0, ABSOLUTE_BBOX, RELATIVE_BBOX}}},
                     BedExitSettings{0.f, 0.5f, 1.f}}}));
}