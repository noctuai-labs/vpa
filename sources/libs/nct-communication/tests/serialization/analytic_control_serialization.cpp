#include <gtest/gtest.h>

#include "nct_communication/analytic_control.hpp"

#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::communication {

using settings::AnalyzedStream;
using settings::AnalyzedStreams;

struct AnalyticControlTestData {
  std::string json_path;
  AnalyticControl expected;
};

class AnalyticControlTest : public ::testing::TestWithParam<AnalyticControlTestData> {
 protected:
  test::AssetPathResolver path_resolver_;
  AnalyticControlSerializer serializer_;
};

namespace {
const UUID APP_ID = "aecdd78a-2873-11ed-a261-0242ac120002";
const UUID REQUEST_ID = "1b2c5850-ccf2-47be-a558-c4515325126d";
const UUID STREAM_ID_1 = "870739a7-7b53-4037-83a3-56a56bc7a9eb";
const UUID STREAM_ID_2 = "af129bce-66a4-4177-817a-071785e0ffbf";
}

TEST_P(AnalyticControlTest, CheckDeserializer) {
  //  given:
  const auto& params = GetParam();
  auto json_content = Filesystem::read_string(path_resolver_.resolve(params.json_path));

  const auto& expected = params.expected;

  //  when:
  auto deserialized = serializer_.from_json_string(json_content);

  //  then:
  EXPECT_EQ(expected, deserialized);
}

const auto settings_for_ppe = []() {
  settings::StreamAnalytics analytics;
  analytics.ppe = ml::PPESettings{0.5, 0.5, 0.5};
  return analytics;
}();

const auto settings_for_firesmoke = []() {
  settings::StreamAnalytics analytics;
  analytics.fire_smoke = ml::FireSmokeSettings{0.5, 0.5};
  return analytics;
}();

const auto settings_for_ppe_and_firesmoke = []() {
  settings::StreamAnalytics analytics;
  analytics.ppe = ml::PPESettings{0.5, 0.5, 0.5};
  analytics.fire_smoke = ml::FireSmokeSettings{0.5, 0.5};
  return analytics;
}();

INSTANTIATE_TEST_SUITE_P(
    AnalyticControlTest, AnalyticControlTest,
    testing::Values(
        AnalyticControlTestData{"analytic_control/no_streams.json",
                                AnalyticControl{REQUEST_ID, APP_ID, AnalyzedStreams{}}},
        AnalyticControlTestData{
            "analytic_control/no_analytic.json",
            AnalyticControl{
                REQUEST_ID, APP_ID,
                AnalyzedStreams{{STREAM_ID_1, AnalyzedStream{StreamSettings{"rtsp://192.168.1.1:554/fhd"}}}}}},
        AnalyticControlTestData{
            "analytic_control/multiple_streams.json",
            AnalyticControl{
                REQUEST_ID, APP_ID,
                AnalyzedStreams{{STREAM_ID_1, AnalyzedStream{StreamSettings{"rtsp://192.168.1.1:554/fhd"}}},
                                {STREAM_ID_2, AnalyzedStream{StreamSettings{"rtsp://192.168.1.2:554/fhd"}}}}}},
        AnalyticControlTestData{
            "analytic_control/firesmoke.json",
            AnalyticControl{REQUEST_ID, APP_ID,
                            AnalyzedStreams{{STREAM_ID_1, AnalyzedStream{StreamSettings{"rtsp://192.168.1.1:554/fhd"},
                                                                         settings_for_firesmoke}}}}},
        AnalyticControlTestData{
            "analytic_control/ppe_and_firesmoke.json",
            AnalyticControl{REQUEST_ID, APP_ID,
                            AnalyzedStreams{{STREAM_ID_1, AnalyzedStream{StreamSettings{"rtsp://192.168.1.1:554/fhd"},
                                                                         settings_for_ppe_and_firesmoke}}}}},
        AnalyticControlTestData{
            "analytic_control/ppe_firesmoke_multiple_streams.json",
            AnalyticControl{
                REQUEST_ID, APP_ID,
                AnalyzedStreams{
                    {STREAM_ID_1, AnalyzedStream{StreamSettings{"rtsp://192.168.1.1:554/fhd"}, settings_for_firesmoke}},
                    {STREAM_ID_2, AnalyzedStream{StreamSettings{"rtsp://192.168.1.2:554/fhd"}, settings_for_ppe}}}}}));
}