#pragma once

#include <nct_core/camera_info.hpp>
#include <nct_core/utils/uuid.hpp>
#include <nct_core/time.hpp>
#include <string>
#include <atomic>
#include <optional>

#include "app_id.hpp"
#include "stream_id_mapper.hpp"
#include "supervisor.hpp"
#include "pipeline_manager.hpp"
#include "pipeline_monitor.hpp"
#include "app_mode_provider.hpp"
#include "settings_manager.hpp"
#include "one_app_pipeline_manager.hpp"

namespace nct::adm {

class Context {
 public:
  AppIDProvider app_id_provider;
  StreamIDResolver stream_id_resolver;
  StreamSupervisor stream_supervisor;
  PipelineManager pipeline_manager;
  OneApplicationPipelineManager one_application_pipeline_manager;
  PipelineMonitor pipeline_monitor;
  AppModeProvider app_mode_provider;
  SettingsManager settings_manager;

  Context(const Context &rhs) = delete;
  Context(Context &&rhs) noexcept = delete;
  Context &operator=(const Context &rhs) = delete;
  Context &operator=(Context &&rhs) noexcept = delete;
  static Context &get_instance();

  void initialize(std::shared_ptr<IPipeline> pipeline);

 private:
  Context();
};

}