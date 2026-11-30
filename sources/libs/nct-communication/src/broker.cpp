#include "nct_communication/broker.hpp"

#include <nct_core/log.hpp>
#include <nct_core/utils/env.hpp>
#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct::communication {

constexpr std::string_view LOG_TAG = "AppBroker";

AppBroker &AppBroker::get_instance() {
  static AppBroker broker;

  return broker;
}

void AppBroker::publish(const Heartbeat &heartbeat) {
  Log::debug(LOG_TAG, fmt::format("Triggering Heartbeat signal: [{}]", heartbeat));
  heartbeat_sig_(heartbeat);
}

void AppBroker::publish(const Startup &startup) {
  Log::debug(LOG_TAG, fmt::format("Triggering Startup signal: [{}]", startup));
  startup_sig_(startup);
}

void AppBroker::publish(const PoisonPill &poison_pill) {
  Log::debug(LOG_TAG, fmt::format("Triggering PoisonPill signal: [{}]", poison_pill));
  poison_pill_sig_(poison_pill);
}

void AppBroker::publish(const StreamStatus &stream_status) {
  Log::debug(LOG_TAG, fmt::format("Triggering StreamStatus signal: [{}]", stream_status));
  stream_status_sig_(stream_status);
}

void AppBroker::publish(const AnalyticRequest &analytic_request) {
  Log::debug(LOG_TAG, fmt::format("Triggering AnalyticRequest signal: [{}])", analytic_request));
  analytic_request_sig_(analytic_request);
}

void AppBroker::publish(const ml::Telemetry &telemetry) {
  Log::trace(LOG_TAG, "Publishing telemetry: {}");
  telemetry_sig_(telemetry);
}

void AppBroker::publish(const SourceStatus &source_status) {
  Log::info(LOG_TAG, fmt::format("Triggering source status changed signal: [{}]", source_status));
  source_status_sig_(source_status);
}

void AppBroker::publish(const NewFrameSaved &new_frame_saved) {
  Log::debug(LOG_TAG, fmt::format("Triggering new frame saved signal: [{}]", new_frame_saved));
  new_frame_saved_sig_(new_frame_saved);
}

void AppBroker::publish(const ObservabilityMessage &observability_message) {
  Log::debug(LOG_TAG, fmt::format("Triggering new performance message signal: [{}]", observability_message));
  observability_message_sig_(observability_message);
}

void AppBroker::publish(const AnalyticControl &analytic_control) {
  Log::info(LOG_TAG, fmt::format("Triggering new analytic control message: [{}]", analytic_control));
  analytic_control_sig_(analytic_control);
}

void AppBroker::publish(const AnalyticControlResponse &analytic_control_response) {
  Log::info(LOG_TAG, "Triggering new analytic control response message: [{}]");
  analytic_control_response_sig_(analytic_control_response);
}

void AppBroker::publish(const LicenseResponse &license_response) {
  Log::info(LOG_TAG, fmt::format("Triggering license response message: [{}]", license_response));
  license_response_sig_(license_response);
}

void AppBroker::publish(const LicenseRequest &license_request) {
  Log::info(LOG_TAG, fmt::format("Triggering license request message: [{}]", license_request));
  license_request_sig_(license_request);
}

BrokerConnection::BrokerConnection(boost::signals2::connection &&connection) : connection_(std::move(connection)) {}
}