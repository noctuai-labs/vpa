#pragma once
#include <functional>
#include <nct_settings/analytics.hpp>

namespace nct::adm {

class PipelineMonitor {
 public:
  using ReadyCallback = std::function<void(const std::set<AnalyticPlugin>&)>;

  explicit PipelineMonitor(const std::set<AnalyticPlugin> &plugins = {});

  void set_required_plugins(const Plugins& plugin_types);
  void report_plugin_initialized(AnalyticPlugin plugin_type);
  void set_on_all_workloads_ready_callback(ReadyCallback callback);
 private:
  void check_satisfied();
  std::set<AnalyticPlugin> already_initialized_;
  std::set<AnalyticPlugin> required_plugins_;
  ReadyCallback callback_;

  bool initialized_ = false;
};
}