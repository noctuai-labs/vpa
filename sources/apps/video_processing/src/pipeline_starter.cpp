#include "video_processing/pipeline_starter.hpp"

#include <nct_communication/broker.hpp>

#include <nct_administration/stream_alive_probe.hpp>
#include "video_processing/communication/batch_total_latency_handler.h"
#include "video_processing/communication/telemetry_publisher.hpp"

#include <fmt/format.h>
#include <nct_core/log.hpp>
namespace nct {

constexpr std::string_view LOG_TAG = "PipelineStarter";

using namespace communication;

std::set<AnalyticTask> translate_analytics_for_backend(std::set<AnalyticTask> tasks) {
  if (tasks.contains(AnalyticTask::Wildfire)) {
    tasks.erase(AnalyticTask::Wildfire);
    tasks.insert(AnalyticTask::FireSmoke);
  }

  return tasks;
}

PipelineStarter::PipelineStarter(PipelineSettings pipeline_settings, bool one_app_enabled,
                                 std::function<void()> on_started_cb)
    : adm_context_(adm::Context::get_instance()), pipeline_settings_(pipeline_settings), on_started_cb_(on_started_cb) {
  if (one_app_enabled) {
    auto& app_broker = AppBroker::get_instance();
    license_response_connection_ = app_broker.on_license_response([this](const LicenseResponse& license_response) {
      Log::debug(LOG_TAG, "Received license response");
      if (license_response.app_id != adm_context_.app_id_provider.get()) {
        Log::debug(LOG_TAG, "Received license response - was not suited for this app instance.");
        return;
      }

      if (pipeline_started_) {
        Log::debug(LOG_TAG, "Received request to start the application that is already started. Skipping");
        return;
      }

      pipeline_settings_.processing.analytics = license_response.enabled_analytics;
      license_received_ = true;
      start_pipeline();
    });

    ask_for_license();
    start_timer();
  } else {
    start_pipeline();
  }
}

void PipelineStarter::start_pipeline() {
  Log::info(LOG_TAG, "Creating main application pipeline");
  auto& app_broker = AppBroker::get_instance();
  auto wait_time = datetime::Seconds(EnvProvider::get("VPA_STARTUP_DELAY_SEC", 3));
  std::this_thread::sleep_for(wait_time);

  Log::info(LOG_TAG, "Building the processing pipeline");
  app_broker.publish(Startup{adm_context_.app_id_provider.get(), pipeline_settings_.processing.max_num_streams,
                             AppState::INITIALIZING,
                             translate_analytics_for_backend(pipeline_settings_.processing.analytics)});

  pipeline_ = std::make_shared<gstreamer::Pipeline>(pipeline_settings_);
  adm_context_.initialize(pipeline_);
  adm_context_.settings_manager.set_app_enabled_analytics(pipeline_settings_.processing.analytics);

  pipeline_->add_result_probe(TelemetryPublisher());
  pipeline_->add_result_probe(BatchTotalLatencyHandler());
  pipeline_->add_result_probe(adm::StreamAliveProbe());

  pipeline_->start();

  Log::info(LOG_TAG, "Pipeline is now ready");
  app_broker.publish(Startup{adm_context_.app_id_provider.get(), pipeline_settings_.processing.max_num_streams,
                             AppState::READY,
                             translate_analytics_for_backend(pipeline_settings_.processing.analytics)});
  on_started_cb_();
  pipeline_started_ = true;
}

void PipelineStarter::ask_for_license() {
  auto& app_broker = AppBroker::get_instance();
  app_broker.publish(LicenseRequest{adm_context_.app_id_provider.get(), generate_uuid()});
}

void PipelineStarter::on_license_timeout() {
  if (!license_received_) {
    Log::warn(LOG_TAG, fmt::format("Did not received license message for {} seconds.", licence_wait_timeout_.count()));
    if (++current_license_activation_retries == max_license_activation_retires_) {
      Log::error(LOG_TAG, "Reached max number of attemptes to get an license. Aborting app");
      abort();
    }
    ask_for_license();
  } else {
    Log::debug(LOG_TAG, "Continuing normal operation after receiving the license");
  }
}

void PipelineStarter::start_timer() {
  timer_.expires_from_now(licence_wait_timeout_);
  timer_.async_wait([this](const boost::system::error_code& error) {
    if (!error) {
      on_license_timeout();
      if (!license_received_) {
        start_timer();
      }
    }
    io_context_.run_one();
  });
  io_context_.run_one();
}
}