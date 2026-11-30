#include <gtest/gtest.h>

#include "nct_communication/analytic_control_response.hpp"

#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::communication {

struct AnalyticControlResponseTestData {
  std::string json_path;
  AnalyticControlResponse expected;
};

class AnalyticControlResponseTest : public ::testing::TestWithParam<AnalyticControlResponseTestData> {
 protected:
  test::AssetPathResolver path_resolver_;
  AnalyticControlResponseSerializer serializer_;
};

namespace {
const std::string APP_UUID = "98f95bd5-1302-4c76-aef7-bad6e7269cb7";
const std::string REQUEST_ID = "aecdd78a-2873-11ed-a261-0242ac120002";
}

TEST_P(AnalyticControlResponseTest, CheckSerializeDeserializer) {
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
    AnalyticControlResponseTest, AnalyticControlResponseTest,
    testing::Values(
        AnalyticControlResponseTestData{
            "analytic_control_response/ok.json",
            AnalyticControlResponse{REQUEST_ID, APP_UUID, AnalyticControlProcessingStatus::OK}},
        AnalyticControlResponseTestData{
            "analytic_control_response/cannot_change_stream_source.json",
            AnalyticControlResponse{REQUEST_ID, APP_UUID, AnalyticControlProcessingStatus::CannotChangeStreamSource,
                                    "Cannot change already connected stream source. More details..."}},
        AnalyticControlResponseTestData{
            "analytic_control_response/invalid_analytics_requested.json",
            AnalyticControlResponse{REQUEST_ID, APP_UUID, AnalyticControlProcessingStatus::InvalidAnalyticsRequested,
                                    "Invalid analytics requested for streams: [stream1]"}}));
}