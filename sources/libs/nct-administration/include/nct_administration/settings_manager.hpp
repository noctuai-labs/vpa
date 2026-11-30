#pragma once

#include <nct_core/utils/uuid.hpp>
#include <nct_core/pipeline/pipeline.hpp>

#include <nct_settings/analytics.hpp>
#include <nct_core/task.hpp>
#include <mutex>

namespace nct::adm {

class SettingsManager {
 public:
  void set(const UUID &stream_id, const settings::StreamAnalytics &analytics);
  void clear(const UUID &stream_id, AnalyticTask task);
  void clear_all(const UUID &stream_id);
  [[nodiscard]] bool is_enabled(const UUID &stream_id, AnalyticTask task) const;
  [[nodiscard]] bool is_any_enabled(const UUID &stream_id, Analytics tasks) const;
  [[nodiscard]] bool has_stream(const UUID &stream_id) const { return running_tasks_.contains(stream_id); };

  [[nodiscard]] bool has_any_analytics_left(const UUID &stream_id) const {
    auto iter = running_tasks_.find(stream_id);
    return iter != running_tasks_.end() && !iter->second.empty();
  }

  const StreamsEnabledAnalytics &enabled_analytics() const { return running_tasks_; }
  const settings::AnalyticModules &pipeline_modules() const { return modules_; }

  void set_app_enabled_analytics(const Analytics &analytics) { app_enabled_analytics_ = analytics; }
  Analytics get_not_supported_requested_analytics(const settings::StreamAnalytics &stream_analytics) const;

 private:
  void disable_task(const UUID &stream_id, AnalyticTask task);

  settings::AnalyticModules modules_;
  StreamsEnabledAnalytics running_tasks_;
  Analytics app_enabled_analytics_;
  std::map<UUID, settings::StreamAnalytics> settings_per_stream;
};
}