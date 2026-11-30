#pragma once
#include <nct_administration/context.hpp>
#include <nct_core/pipeline/pipeline.hpp>
#include <nct_core/log.hpp>
#include <nct_core/utils/env.hpp>

#include "video_processing/gstreamer/gst_pipeline.hpp"

#include <boost/asio.hpp>

namespace nct {

class PipelineStarter {
 public:
  explicit PipelineStarter(PipelineSettings pipeline_settings, bool one_app_enabled,
                           std::function<void()> on_started_cb);

 private:
  adm::Context& adm_context_;
  PipelineSettings pipeline_settings_;
  std::shared_ptr<IPipeline> pipeline_;

  std::function<void()> on_started_cb_;
  std::optional<communication::BrokerConnection> license_response_connection_;

  bool pipeline_started_{false};
  bool license_received_{false};
  int32_t max_license_activation_retires_{EnvProvider::get("VPA_LICENSE_REQUEST_MAX_RETRIES", 3)};
  int32_t current_license_activation_retries{0};
  datetime::Seconds licence_wait_timeout_{EnvProvider::get("VPA_LICENSE_AWAIT_TIMEOUT_SECONDS", 10)};

  boost::asio::io_context io_context_;
  boost::asio::steady_timer timer_{io_context_};

  void start_pipeline();
  void ask_for_license();
  void on_license_timeout();
  void start_timer();
};
}