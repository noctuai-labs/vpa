#include <gtest/gtest.h>
#include "nct_communication/analytics.hpp"

namespace nct::communication {

class AnalyticsRequestCorrectness : public ::testing::Test {};

TEST_F(AnalyticsRequestCorrectness, CheckStopRequestValid) {
  EXPECT_NO_THROW(auto req = AnalyticRequest(AnalyticAction::STOP, generate_uuid(),
                                             Analytics({AnalyticTask::FireSmoke}), generate_uuid()););
}

TEST_F(AnalyticsRequestCorrectness, CheckStartRequestInvalid) {
  EXPECT_THROW(auto req = AnalyticRequest(AnalyticAction::START, generate_uuid(), Analytics({AnalyticTask::FireSmoke}),
                                          generate_uuid()),  // missing stream
               InvalidRequest);

  auto stream = StreamSettings{"rtsp://192.168.1.1"};
  stream.username = "username";
  stream.password = "passwd";
  EXPECT_THROW(auto req = AnalyticRequest(AnalyticAction::START, generate_uuid(), Analytics({AnalyticTask::FireSmoke}),
                                          generate_uuid(), stream,
                                          std::nullopt),  // missing analytics
               InvalidRequest);
}
}