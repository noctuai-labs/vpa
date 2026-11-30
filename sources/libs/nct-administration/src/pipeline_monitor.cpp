#include "nct_administration/pipeline_monitor.hpp"
#include "logging.hpp"

namespace nct::adm {

PipelineMonitor::PipelineMonitor(const std::set<AnalyticPlugin> &plugins) :
    required_plugins_(plugins) {}

void PipelineMonitor::set_required_plugins(const std::set<AnalyticPlugin>& plugin_types) {
  required_plugins_ = plugin_types;
  initialized_ = false;
  check_satisfied();
}

void PipelineMonitor::report_plugin_initialized(AnalyticPlugin plugin_type) {
  Log::info(LOG_TAG, fmt::format("Initialized plugin: {}", (int) plugin_type));

  already_initialized_.insert(plugin_type);
  if (required_plugins_.count(plugin_type) == 0) {
    Log::info(LOG_TAG, fmt::format("Plugin: {} was initialized, but its not required. Skipping.", (int)plugin_type));
    return;
  }

  check_satisfied();
}

void PipelineMonitor::set_on_all_workloads_ready_callback(ReadyCallback callback) {
  callback_ = callback;
}

void PipelineMonitor::check_satisfied() {
  if (initialized_) { return; }

  auto remaining = std::set<AnalyticPlugin>();

  std::set_difference(required_plugins_.begin(), required_plugins_.end(),
                      already_initialized_.begin(), already_initialized_.end(),
                      std::inserter(remaining, remaining.begin()));

  if (remaining.empty()) {
    initialized_ = true;
    if (callback_) callback_(required_plugins_);
  }
}

}