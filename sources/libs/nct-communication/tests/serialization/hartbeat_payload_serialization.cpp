#include <gtest/gtest.h>

#include "nct_communication/heartbeat.hpp"

#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::communication {

struct HeartbeatSerializerTestData {
  std::string json_path;
  Heartbeat expected;
};

class HeartbeatSerializerTest : public ::testing::TestWithParam<HeartbeatSerializerTestData> {
 protected:
  test::AssetPathResolver path_resolver_;
  HeartbeatSerializer serializer_;
};

namespace {
const std::string APP_ID = "aecdd78a-2873-11ed-a261-0242ac120002";
const std::string STREAM_1_ID = "5096a806-326c-11ed-a261-0242ac120002";
const std::string STREAM_2_ID = "59a2306e-326c-11ed-a261-0242ac120002";
}

TEST_P(HeartbeatSerializerTest, CheckSerializeDeserializer) {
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
    HeartbeatSerializerTest, HeartbeatSerializerTest,
    testing::Values(
        HeartbeatSerializerTestData{"heartbeat/sample_1_stream.json",
                                    Heartbeat{APP_ID, {{STREAM_1_ID, {AnalyticTask::FireSmoke}}}}},
        HeartbeatSerializerTestData{
            "heartbeat/sample_2_streams.json",
            Heartbeat{APP_ID, {{STREAM_1_ID, {AnalyticTask::FireSmoke}}, {STREAM_2_ID, {AnalyticTask::PPE}}}}},
        HeartbeatSerializerTestData{
            "heartbeat/sample_2_streams_multiple_analytics.json",
            Heartbeat{APP_ID,
                      {{STREAM_1_ID, {AnalyticTask::FireSmoke, AnalyticTask::FallDetection}},
                       {STREAM_2_ID, {AnalyticTask::PPE, AnalyticTask::FireSmoke, AnalyticTask::FlareInspection}}}}}));
}