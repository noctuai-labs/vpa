#include "nct_core/task.hpp"
#include <nct_json/json.hpp>

#include <magic_enum.hpp>
#include <boost/range/adaptor/indexed.hpp>
#include <fmt/format.h>
#include <nct_core/log.hpp>

namespace nct {

std::optional<AnalyticTask> analytic_task_from_string(const std::string &task_name) {
  if (task_name == "FireSmoke") return AnalyticTask::FireSmoke;
  if (task_name == "FallDetection") return AnalyticTask::FallDetection;
  if (task_name == "PPE") return AnalyticTask::PPE;
  if (task_name == "BedExit") return AnalyticTask::BedExit;
  if (task_name == "Wildfire") return AnalyticTask::Wildfire;
  if (task_name == "FlareInspection") return AnalyticTask::FlareInspection;
  if (task_name == "IntruderDetection") return AnalyticTask::IntruderDetection;
  if (task_name == "FireSmokeTunnel" || task_name == "FiresmokeTunnel") return AnalyticTask::FireSmokeTunnel;

  Log::error(fmt::format("Cannot parse the analytic task from string, got: {}", task_name));
  return std::nullopt;
}
std::ostream &operator<<(std::ostream &os, const AnalyticTask &analytic_task) {
  os << magic_enum::enum_name(analytic_task);
  return os;
}

std::ostream &operator<<(std::ostream &os, const AnalyticPlugin &analytic_plugin) {
  os << magic_enum::enum_name(analytic_plugin);
  return os;
}

std::ostream &operator<<(std::ostream &os, const Analytics &analytics) {
  os << '{';
  for (const auto &elem : analytics | boost::adaptors::indexed(0)) {
    if (elem.index() > 0) os << ", ";
    os << elem.value();
  }
  os << '}';

  return os;
}

std::ostream &operator<<(std::ostream &os, const Plugins &plugins) {
  os << '{';
  for (const auto &elem : plugins | boost::adaptors::indexed(0)) {
    if (elem.index() > 0) os << ", ";
    os << elem.value();
  }
  os << '}';

  return os;
}

std::ostream &operator<<(std::ostream &os, const StreamsEnabledAnalytics &streams_enabled_analytics) {
  for (const auto &elem : streams_enabled_analytics | boost::adaptors::indexed(0)) {
    if (elem.index() > 0) os << ",\n";
    os << '\t' << elem.value().first << ": " << elem.value().second;
  }

  return os;
}

AnalyticTask TaskSerializer::from_json(const nlohmann::json &json) const {
  auto value = magic_enum::enum_cast<AnalyticTask>(json.get<std::string>());
  if (!value.has_value()) {
    throw NoctuaiError(fmt::format("Not supported Analytic task: {}", json.get<std::string>()));
  }

  return *value;
}

nlohmann::json TaskSerializer::to_json(const AnalyticTask &object) const {
  return nlohmann::json(magic_enum::enum_name(object));
}

Analytics AnalyticsSerializer::from_json(const nlohmann::json &json) const {
  Analytics analytics;

  for (const auto &item : json) {
    analytics.insert(task_serializer_.from_json(item));
  }

  return analytics;
}

nlohmann::json AnalyticsSerializer::to_json(const Analytics &object) const {
  auto array = nlohmann::json::array();
  for (const auto &task : object) {
    array.push_back(task_serializer_.to_json(task));
  }

  return array;
}

StreamsEnabledAnalytics StreamsEnabledAnalyticsSerializer::from_json(const nlohmann::json &json) const {
  auto streams = StreamsEnabledAnalytics();

  for (const auto &[stream_uuid, enabled_analytics] : json.items()) {
    streams[stream_uuid] = analytics_serializer_.from_json(enabled_analytics);
  }

  return streams;
}

nlohmann::json StreamsEnabledAnalyticsSerializer::to_json(const StreamsEnabledAnalytics &object) const {
  auto json = nlohmann::json::object();

  for (const auto &[stream_uuid, enabled_analytics] : object) {
    json[stream_uuid] = analytics_serializer_.to_json(enabled_analytics);
  }

  return json;
}
}
