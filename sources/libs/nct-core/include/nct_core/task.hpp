#pragma once
#include "nct_core/utils/uuid.hpp"
#include "nct_core/serialization.hpp"

#include <map>
#include <set>
#include <vector>
#include <ostream>
#include <unordered_map>

namespace nct {

/**
 * This referes to the whole solution. Remember -> Task consists of one or more plugins
 */
enum class AnalyticTask {
  FireSmoke,
  FallDetection,
  PPE,
  BedExit,
  Wildfire,
  FlareInspection,
  FireSmokeTunnel,
  IntruderDetection
};

std::optional<AnalyticTask> analytic_task_from_string(const std::string &task_name);

/**
 * Atomic part of the analytic pipeline.
 * Can be shared between different tasks.
 */
enum class AnalyticPlugin {
  OSD,
  Detector,
  Tracker,
  FireSmoke,
  PoseEstimation,
  ActionClassification,
  PPE,
  FallDetectionCls,
  IntruderDetection,
  AppearanceAnomaly,
  MotionAnomaly,
  BedExit,
  Wildfire,
  FlareInspection,
  FireSmokeTunnel,
  JpegDump
};

using Analytics = std::set<AnalyticTask>;
using Plugins = std::set<AnalyticPlugin>;
using StreamsEnabledAnalytics = std::unordered_map<UUID, Analytics>;

std::ostream &operator<<(std::ostream &os, const AnalyticTask &analytic_task);
std::ostream &operator<<(std::ostream &os, const AnalyticPlugin &analytic_plugin);
std::ostream &operator<<(std::ostream &os, const Analytics &analytics);
std::ostream &operator<<(std::ostream &os, const Plugins &plugins);
std::ostream &operator<<(std::ostream &os, const StreamsEnabledAnalytics &streams_enabled_analytics);

class TaskSerializer : public Serializer<AnalyticTask> {
 public:
  AnalyticTask from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const AnalyticTask &object) const override;
};

class AnalyticsSerializer : public Serializer<Analytics> {
 public:
  Analytics from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const Analytics &object) const override;

 private:
  TaskSerializer task_serializer_;
};

class StreamsEnabledAnalyticsSerializer : public Serializer<StreamsEnabledAnalytics> {
 public:
  StreamsEnabledAnalytics from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const StreamsEnabledAnalytics &object) const override;

 private:
  AnalyticsSerializer analytics_serializer_;
};

}