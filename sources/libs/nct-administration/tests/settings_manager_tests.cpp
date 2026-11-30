#include <nct_administration/settings_manager.hpp>
#include <gtest/gtest.h>

namespace nct::adm {

using namespace ml;
class SettingsManagerTests : public ::testing::Test {
 protected:
  const UUID TEST_UUID_1 = "464dc055-a7e7-42b8-a9d0-6f3953f6dfc5";
  const UUID TEST_UUID_2 = "f1acbb5e-124a-4735-8b9b-fa0040de536f";
};

TEST_F(SettingsManagerTests, CheckHasStream) {
  //  given:
  SettingsManager settings_manager;

  //  when:
  EXPECT_FALSE(settings_manager.has_stream(TEST_UUID_1));
  settings_manager.set(TEST_UUID_1, settings::StreamAnalytics{FireSmokeSettings()});
  EXPECT_TRUE(settings_manager.has_stream(TEST_UUID_1));

  settings_manager.clear(TEST_UUID_1, AnalyticTask::FireSmoke);
  EXPECT_FALSE(settings_manager.has_stream(TEST_UUID_1));
}

TEST_F(SettingsManagerTests, CheckHasStreamWhenMultipleSet) {
  //  given:
  SettingsManager settings_manager;

  //  when:
  EXPECT_FALSE(settings_manager.has_stream(TEST_UUID_1));
  settings_manager.set(TEST_UUID_1, settings::StreamAnalytics{FireSmokeSettings(), FallDetectionSettings()});
  EXPECT_TRUE(settings_manager.has_stream(TEST_UUID_1));

  settings_manager.clear(TEST_UUID_1, AnalyticTask::FireSmoke);
  EXPECT_TRUE(settings_manager.has_stream(TEST_UUID_1));

  settings_manager.clear(TEST_UUID_1, AnalyticTask::FallDetection);
  EXPECT_FALSE(settings_manager.has_stream(TEST_UUID_1));
}

TEST_F(SettingsManagerTests, CheckHasAnyAnalyticLeft) {
  //  given:
  SettingsManager settings_manager;

  //  when:
  EXPECT_FALSE(settings_manager.has_any_analytics_left(TEST_UUID_1));
  settings_manager.set(TEST_UUID_1, settings::StreamAnalytics{FireSmokeSettings(), FallDetectionSettings()});
  EXPECT_TRUE(settings_manager.has_any_analytics_left(TEST_UUID_1));

  settings_manager.clear(TEST_UUID_1, AnalyticTask::FireSmoke);
  EXPECT_TRUE(settings_manager.has_any_analytics_left(TEST_UUID_1));

  settings_manager.clear(TEST_UUID_1, AnalyticTask::FallDetection);
  EXPECT_FALSE(settings_manager.has_any_analytics_left(TEST_UUID_1));
}

TEST_F(SettingsManagerTests, CheckRetreivingSettings) {
  //  given:
  SettingsManager settings_manager;

  //  when:
  settings_manager.set(TEST_UUID_1, settings::StreamAnalytics{FireSmokeSettings{0.3, 0.2}});

  const auto &modules = settings_manager.pipeline_modules();
  settings::AnalyticModules expected;
  expected.fire_smoke = settings::FireSmokeModule{
      settings::StreamAnalyticsMap<FireSmokeSettings>({{TEST_UUID_1, FireSmokeSettings{0.3, 0.2}}})};

  EXPECT_EQ(modules, expected);
}

TEST_F(SettingsManagerTests, CheckRetreivingSettingsMultipleStreams) {
  //  given:
  SettingsManager settings_manager;

  //  when:
  settings_manager.set(TEST_UUID_1, settings::StreamAnalytics{FireSmokeSettings{0.3, 0.2}});

  settings_manager.set(TEST_UUID_2, settings::StreamAnalytics{FireSmokeSettings{0.4, 0.5}});

  const auto &modules = settings_manager.pipeline_modules();
  settings::AnalyticModules expected;
  expected.fire_smoke = settings::FireSmokeModule{settings::StreamAnalyticsMap<FireSmokeSettings>(
      {{TEST_UUID_1, FireSmokeSettings{0.3, 0.2}}, {TEST_UUID_2, FireSmokeSettings{0.4, 0.5}}})};

  EXPECT_EQ(modules, expected);
}

TEST_F(SettingsManagerTests, CheckRetreivingSettingsAfterDisabled) {
  //  given:
  SettingsManager settings_manager;

  //  when:
  settings_manager.set(TEST_UUID_1, settings::StreamAnalytics{FireSmokeSettings{0.3, 0.2}});

  settings_manager.clear(TEST_UUID_1, AnalyticTask::FireSmoke);

  const auto &modules = settings_manager.pipeline_modules();
  auto expected = settings::AnalyticModules();

  EXPECT_EQ(modules, expected);
}

TEST_F(SettingsManagerTests, CheckDetectingUnsupportedNoneEnabled) {
  SettingsManager settings_manager;
  settings_manager.set_app_enabled_analytics(Analytics{AnalyticTask::PPE, AnalyticTask::FireSmoke});

  settings::StreamAnalytics stream_analytics;

  EXPECT_EQ(Analytics{}, settings_manager.get_not_supported_requested_analytics(stream_analytics));
}

TEST_F(SettingsManagerTests, CheckDetectingUnsupportedSingle) {
  SettingsManager settings_manager;
  settings_manager.set_app_enabled_analytics(Analytics{AnalyticTask::PPE, AnalyticTask::FireSmoke});

  settings::StreamAnalytics stream_analytics;
  stream_analytics.tunnel_fire_smoke = FireSmokeSettings{};

  EXPECT_EQ(Analytics{AnalyticTask::FireSmokeTunnel},
            settings_manager.get_not_supported_requested_analytics(stream_analytics));
}

TEST_F(SettingsManagerTests, CheckDetectingUnsupportedMultiple) {
  SettingsManager settings_manager;
  settings_manager.set_app_enabled_analytics(Analytics{AnalyticTask::PPE, AnalyticTask::FireSmoke});

  settings::StreamAnalytics stream_analytics;
  stream_analytics.tunnel_fire_smoke = FireSmokeSettings{};
  stream_analytics.bed_exit = BedExitSettings{};

  const auto expected = Analytics{AnalyticTask::FireSmokeTunnel, AnalyticTask::BedExit};
  EXPECT_EQ(expected, settings_manager.get_not_supported_requested_analytics(stream_analytics));
}

TEST_F(SettingsManagerTests, CheckDetectingUnsupportedAllEnabled) {
  SettingsManager settings_manager;
  settings_manager.set_app_enabled_analytics(Analytics{AnalyticTask::PPE, AnalyticTask::FireSmoke});

  settings::StreamAnalytics stream_analytics;
  stream_analytics.ppe = PPESettings{};
  stream_analytics.fire_smoke = FireSmokeSettings{};

  const auto expected = Analytics{};
  EXPECT_EQ(expected, settings_manager.get_not_supported_requested_analytics(stream_analytics));
}
}