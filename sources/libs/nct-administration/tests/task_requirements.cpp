#include <gtest/gtest.h>
#include <nct_administration/task_requirements.hpp>

namespace nct {

class TaskRequirementsTests : public ::testing::Test {};

TEST_F(TaskRequirementsTests, CheckFireSmoke) {
  EXPECT_EQ(TaskRequirements::get_required_plugins(Analytics({AnalyticTask::FireSmoke})),
            Plugins({AnalyticPlugin::FireSmoke}));
  EXPECT_EQ(TaskRequirements::get_required_plugins(Analytics({AnalyticTask::FireSmokeTunnel})),
            Plugins({AnalyticPlugin::FireSmokeTunnel}));
  EXPECT_EQ(TaskRequirements::get_required_plugins(Analytics({AnalyticTask::FlareInspection})),
            Plugins({AnalyticPlugin::FlareInspection}));
  EXPECT_EQ(TaskRequirements::get_required_plugins(Analytics({AnalyticTask::Wildfire})),
            Plugins({AnalyticPlugin::Wildfire}));
  EXPECT_EQ(TaskRequirements::get_required_plugins(Analytics({AnalyticTask::FireSmoke, AnalyticTask::FireSmokeTunnel})),
            Plugins({AnalyticPlugin::FireSmoke, AnalyticPlugin::FireSmokeTunnel}));
  EXPECT_EQ(TaskRequirements::get_required_plugins(Analytics({AnalyticTask::FireSmoke, AnalyticTask::FireSmokeTunnel,
                                                              AnalyticTask::FlareInspection, AnalyticTask::Wildfire})),
            Plugins({AnalyticPlugin::FireSmoke, AnalyticPlugin::FireSmokeTunnel, AnalyticPlugin::Wildfire,
                     AnalyticPlugin::FlareInspection}));
}

TEST_F(TaskRequirementsTests, CheckDetectorBased) {
  EXPECT_EQ(TaskRequirements::get_required_plugins(Analytics({AnalyticTask::PPE})),
            Plugins({AnalyticPlugin::Detector, AnalyticPlugin::Tracker, AnalyticPlugin::PPE}));

  EXPECT_EQ(TaskRequirements::get_required_plugins(Analytics({AnalyticTask::PPE, AnalyticTask::FallDetection})),
            Plugins({AnalyticPlugin::Detector, AnalyticPlugin::Tracker, AnalyticPlugin::PPE,
                     AnalyticPlugin::FallDetectionCls}));

  EXPECT_EQ(TaskRequirements::get_required_plugins(
                Analytics({AnalyticTask::PPE, AnalyticTask::FallDetection, AnalyticTask::BedExit})),
            Plugins({AnalyticPlugin::Detector, AnalyticPlugin::Tracker, AnalyticPlugin::PPE,
                     AnalyticPlugin::FallDetectionCls, AnalyticPlugin::BedExit}));
}
}