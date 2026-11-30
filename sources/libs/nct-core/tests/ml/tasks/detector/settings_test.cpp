#include <gtest/gtest.h>

#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct DetectorSettingsTestParams {
  std::string json_path;
  DetectorSettings expected;
};

class DetectorSettingsSerializerTests : public ::testing::TestWithParam<DetectorSettingsTestParams> {
 protected:
  DetectorSettingsSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/detector/settings"};
};

TEST_P(DetectorSettingsSerializerTests, DetectorSettingsSerializerTests) {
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
    DetectorSettingsSerializerTests, DetectorSettingsSerializerTests,
    ::testing::Values(DetectorSettingsTestParams{"only_people.json", DetectorSettings{0.5f, {ml::ObjectLabel::PERSON}}},
                      DetectorSettingsTestParams{
                          "multiple_classes.json",
                          DetectorSettings{0.5f, {ml::ObjectLabel::BOAT, ml::ObjectLabel::BED}}}));
}