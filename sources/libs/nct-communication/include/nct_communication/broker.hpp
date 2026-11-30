#pragma once

#include "heartbeat.hpp"
#include "poison_pill.hpp"
#include "startup.hpp"
#include "stream_status.hpp"
#include "analytics.hpp"
#include "telemetry.hpp"
#include "new_frame_saved.hpp"
#include "observability_messages.hpp"
#include "analytic_control.hpp"
#include "analytic_control_response.hpp"
#include "license.hpp"

#include <boost/signals2.hpp>
#include <functional>

namespace nct::communication {

class BrokerConnection {
 public:
  explicit BrokerConnection(boost::signals2::connection &&conn);
  BrokerConnection() = default;

 private:
  std::optional<boost::signals2::scoped_connection> connection_;
};

class AppBroker {
 public:
  static AppBroker &get_instance();

  AppBroker(const AppBroker &) = delete;
  AppBroker(AppBroker &&) = delete;
  AppBroker operator=(AppBroker &&) = delete;
  AppBroker operator=(const AppBroker &) = delete;
  ~AppBroker() = default;

  void publish(const Heartbeat &heartbeat);
  [[nodiscard]] BrokerConnection on_heartbeat(std::function<void(const Heartbeat &)> slot) {
    return BrokerConnection(heartbeat_sig_.connect(slot));
  }

  void publish(const PoisonPill &poison_pill);
  [[nodiscard]] BrokerConnection on_poison_pill(std::function<void(const PoisonPill &)> slot) {
    return BrokerConnection(poison_pill_sig_.connect(slot));
  }

  void publish(const Startup &startup);
  [[nodiscard]] BrokerConnection on_startup(std::function<void(const Startup &)> slot) {
    return BrokerConnection(startup_sig_.connect(slot));
  }

  void publish(const StreamStatus &stream_status);
  [[nodiscard]] BrokerConnection on_stream_status(std::function<void(const StreamStatus &)> slot) {
    return BrokerConnection(stream_status_sig_.connect(slot));
  }

  void publish(const AnalyticRequest &analytic_request);
  [[nodiscard]] BrokerConnection on_analytic_request(std::function<void(const AnalyticRequest &)> slot) {
    return BrokerConnection(analytic_request_sig_.connect(slot));
  }

  void publish(const ml::Telemetry &telemetry);
  [[nodiscard]] BrokerConnection on_telemetry(std::function<void(const ml::Telemetry &)> slot) {
    return BrokerConnection(telemetry_sig_.connect(slot));
  }

  void publish(const SourceStatus &source_status);
  [[nodiscard]] BrokerConnection on_source_status_changed(std::function<void(const SourceStatus &)> slot) {
    return BrokerConnection(source_status_sig_.connect(slot));
  }

  void publish(const NewFrameSaved &new_frame_saved);
  [[nodiscard]] BrokerConnection on_new_frame_saved(std::function<void(const NewFrameSaved &)> slot) {
    return BrokerConnection(new_frame_saved_sig_.connect(slot));
  }

  void publish(const ObservabilityMessage &observability_message);
  [[nodiscard]] BrokerConnection on_performance_message(std::function<void(const ObservabilityMessage &)> slot) {
    return BrokerConnection(observability_message_sig_.connect(slot));
  }

  void publish(const AnalyticControl &analytic_control);
  [[nodiscard]] BrokerConnection on_analytic_control(std::function<void(const AnalyticControl &)> slot) {
    return BrokerConnection(analytic_control_sig_.connect(slot));
  }

  void publish(const AnalyticControlResponse &analytic_control_response);
  [[nodiscard]] BrokerConnection on_analytic_control_response(
      std::function<void(const AnalyticControlResponse &)> slot) {
    return BrokerConnection(analytic_control_response_sig_.connect(slot));
  }

  void publish(const LicenseResponse &license_response);
  [[nodiscard]] BrokerConnection on_license_response(std::function<void(const LicenseResponse &)> slot) {
    return BrokerConnection(license_response_sig_.connect(slot));
  }

  void publish(const LicenseRequest &license_request);
  [[nodiscard]] BrokerConnection on_license_request(std::function<void(const LicenseRequest &)> slot) {
    return BrokerConnection(license_request_sig_.connect(slot));
  }

 private:
  AppBroker() = default;

  boost::signals2::signal<void(const Heartbeat &)> heartbeat_sig_;
  boost::signals2::signal<void(const PoisonPill &)> poison_pill_sig_;
  boost::signals2::signal<void(const Startup &)> startup_sig_;
  boost::signals2::signal<void(const StreamStatus &)> stream_status_sig_;
  boost::signals2::signal<void(const AnalyticRequest &)> analytic_request_sig_;
  boost::signals2::signal<void(const ml::Telemetry &)> telemetry_sig_;
  boost::signals2::signal<void(const SourceStatus &)> source_status_sig_;
  boost::signals2::signal<void(const NewFrameSaved &)> new_frame_saved_sig_;
  boost::signals2::signal<void(const ObservabilityMessage &)> observability_message_sig_;
  boost::signals2::signal<void(const AnalyticControl &)> analytic_control_sig_;
  boost::signals2::signal<void(const AnalyticControlResponse &)> analytic_control_response_sig_;
  boost::signals2::signal<void(const LicenseRequest &)> license_request_sig_;
  boost::signals2::signal<void(const LicenseResponse &)> license_response_sig_;
};

template <typename MessageT, typename... Args>
void publish_observability_message(Args &&...args) {
  ObservabilityMessage message = MessageT{std::forward<Args>(args)...};
  AppBroker::get_instance().publish(message);
}

}