#include <gtest/gtest.h>
#include "nct_communication/startup.hpp"

#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::communication {

struct StartupSerializerTestData {
  std::string json_path;
  Startup expected;
};

class StartupSerializerTest : public ::testing::TestWithParam<StartupSerializerTestData> {
 protected:
  test::AssetPathResolver path_resolver_;
  StartupSerializer serializer_;
};

namespace {
const std::string APP_ID = "aecdd78a-2873-11ed-a261-0242ac120002";
}

TEST_P(StartupSerializerTest, CheckSerializeDeserializer) {
  //  given:
  const auto& params = GetParam();
  auto json_content = Filesystem::read_string(path_resolver_.resolve(params.json_path));

  const auto& expected = params.expected;

  //  when:
  auto serialized = serializer_.to_json_string(expected);
  auto deserialized = serializer_.from_json_string(json_content);

  //  then:
  EXPECT_EQ(expected, deserialized);
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

INSTANTIATE_TEST_SUITE_P(
    StartupSerializerTest, StartupSerializerTest,
    testing::Values(StartupSerializerTestData{"startup/initializing.json",
                                              Startup{APP_ID, 40, AppState::INITIALIZING, {AnalyticTask::FireSmoke}}},
                    StartupSerializerTestData{"startup/ready.json",
                                              Startup{APP_ID, 40, AppState::READY, {AnalyticTask::FireSmoke}}}));
}