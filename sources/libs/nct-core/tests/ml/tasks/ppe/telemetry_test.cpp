#include <gtest/gtest.h>

#include <nct_core/ml/tasks/ppe.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct PPETelemetryTestData {
  std::string path;
  PPETelemetryItem telemetry_item;
};

class PPETelemetrySerializationTest : public ::testing::TestWithParam<PPETelemetryTestData> {
 protected:
  PPETelemetryItemSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/ppe/telemetry"};
};

TEST_P(PPETelemetrySerializationTest, CheckSerializationDeserialization) {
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
const PPESettings SETTINGS{0.0f, 0.5f, 1.0f};
}

INSTANTIATE_TEST_SUITE_P(
    PPETelemetrySerializationTest, PPETelemetrySerializationTest,
    ::testing::Values(
        PPETelemetryTestData{"no_people.json", PPETelemetryItem{PPETelemetry{}, SETTINGS}},
        PPETelemetryTestData{
            "single_person_full_equipped.json",
            PPETelemetryItem{PPETelemetry{{PPEPerson{
                                 DetectedObject{1, ObjectLabel::PERSON, 0.5, ABSOLUTE_BBOX, RELATIVE_BBOX},
                                 PPEItem{DetectionStatus::DETECTED, 1.0}, PPEItem{DetectionStatus::DETECTED, 1.0}}}},
                             SETTINGS}},
        PPETelemetryTestData{
            "multiple_people_one_without_ppe.json",
            PPETelemetryItem{
                PPETelemetry{
                    {PPEPerson{DetectedObject{1, ObjectLabel::PERSON, 0.5, ABSOLUTE_BBOX, RELATIVE_BBOX},
                               PPEItem{DetectionStatus::DETECTED, 1.0}, PPEItem{DetectionStatus::DETECTED, 1.0}},
                     PPEPerson{DetectedObject{2, ObjectLabel::PERSON, 0.5, ABSOLUTE_BBOX, RELATIVE_BBOX},
                               PPEItem{DetectionStatus::NOT_DETECTED, 0.5f}, PPEItem{DetectionStatus::DETECTED, 1.0}},
                     PPEPerson{DetectedObject{3, ObjectLabel::PERSON, 0.5, ABSOLUTE_BBOX, RELATIVE_BBOX},
                               PPEItem{DetectionStatus::DETECTED, 1.0}, PPEItem{DetectionStatus::NOT_DETECTED, 0.5f}}}},
                SETTINGS}}));
}