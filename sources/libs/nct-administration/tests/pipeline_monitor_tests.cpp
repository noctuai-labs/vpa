#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <nct_administration/pipeline_monitor.hpp>

namespace nct::adm {

class MockCallback {
 public:
  void operator()(const std::set<AnalyticPlugin> &plugin) {
    mockedOperator(plugin);
  }
  MOCK_METHOD(void, mockedOperator, (const std::set<AnalyticPlugin>&), ());
};

class PipelineMonitorTests : public testing::Test {

};

TEST_F(PipelineMonitorTests, CheckCallbackFired) {
  auto monitor = PipelineMonitor({AnalyticPlugin::FireSmoke});
  MockCallback callback;

  monitor.set_on_all_workloads_ready_callback([&callback](auto plugins) {
    callback(plugins);
  });

  EXPECT_CALL(callback, mockedOperator(std::set({AnalyticPlugin::FireSmoke})));
  monitor.report_plugin_initialized(AnalyticPlugin::FireSmoke);
}

TEST_F(PipelineMonitorTests, CheckCallbackFiredOnlyAfterPLugins) {
  auto monitor = PipelineMonitor({AnalyticPlugin::FireSmoke});
  MockCallback callback;

  monitor.set_on_all_workloads_ready_callback([&callback](auto plugins) {
    callback(plugins);
  });

  EXPECT_CALL(callback, mockedOperator(std::set({AnalyticPlugin::FireSmoke}))).Times(1);

  monitor.report_plugin_initialized(AnalyticPlugin::Detector);
  monitor.report_plugin_initialized(AnalyticPlugin::FireSmoke);

}

TEST_F(PipelineMonitorTests, CheckCallbackCalledAfterSetting) {
  auto monitor = PipelineMonitor();
  MockCallback callback;

  monitor.set_on_all_workloads_ready_callback([&callback](auto plugins) {
    callback(plugins);
  });

  EXPECT_CALL(callback, mockedOperator(std::set({AnalyticPlugin::FireSmoke}))).Times(1);

  monitor.report_plugin_initialized(AnalyticPlugin::FireSmoke);
  monitor.set_required_plugins(std::set{AnalyticPlugin::FireSmoke});
}

TEST_F(PipelineMonitorTests, CheckCallbackCalledMultipleTimes) {
  auto monitor = PipelineMonitor(std::set{AnalyticPlugin::FireSmoke});
  MockCallback callback;

  monitor.set_on_all_workloads_ready_callback([&callback](auto plugins) {
    callback(plugins);
  });

  EXPECT_CALL(callback, mockedOperator(std::set({AnalyticPlugin::FireSmoke}))).Times(1);

  monitor.report_plugin_initialized(AnalyticPlugin::FireSmoke);

  monitor.set_required_plugins(std::set{AnalyticPlugin::FireSmoke, AnalyticPlugin::Detector});
  EXPECT_CALL(callback, mockedOperator(std::set({AnalyticPlugin::FireSmoke, AnalyticPlugin::Detector}))).Times(1);
  monitor.report_plugin_initialized(AnalyticPlugin::Detector);
}

}