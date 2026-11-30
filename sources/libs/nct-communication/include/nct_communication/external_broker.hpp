#pragma once
#include "broker.hpp"

#include <nct_core/utils/env.hpp>
#include <nct_core/communication/broker_connector.hpp>

#include <string>
#include <memory>

namespace nct::communication {

struct BrokerTopics {
  std::string heartbeat{"Heartbeat"};
  std::string poison_pill{"PoisonPill"};
  std::string startup{"Startup"};
  std::string stream_status{"StreamStatus"};
  std::string analytic_request{"Analytic"};
  std::string telemetry{"Telemetry"};
  std::string frame_saved{"FrameSaved"};
  std::string analytic_control{"AnalyticControl"};
  std::string analytic_control_response{"AnalyticControlResponse"};
  std::string license_request{"LicenseRequest"};
  std::string license_response{"LicenseResponse"};
};

template <typename MessageT>
struct ChannelSupport {
  std::string topic;
  std::unique_ptr<Serializer<MessageT>> serializer;
  std::optional<SubscriberID> subscriber_id = std::nullopt;

  ChannelSupport(const std::string_view &topic, std::unique_ptr<Serializer<MessageT>> &&serializer)
      : topic(topic), serializer(std::move(serializer)) {
    if (this->serializer == nullptr) {
      throw InvalidArgument("Serializer in Channel Support must not be a null");
    }
  }
};

class ExternalBroker {
 public:
  explicit ExternalBroker(std::unique_ptr<IBrokerConnector> &&connector, const BrokerTopics &topics = {});

  void flush();

 private:
  std::unique_ptr<IBrokerConnector> connector_;
  ChannelSupport<HeartbeatMessage> heartbeat_channel_;
  ChannelSupport<PoisonPillMessage> poison_pill_channel_;
  ChannelSupport<StartupMessage> startup_channel_;
  ChannelSupport<StreamStatusMessage> stream_status_channel_;
  ChannelSupport<AnalyticRequestMessage> analytic_request_channel_;
  ChannelSupport<TelemetryMessage> telemetry_channel_;
  ChannelSupport<NewFrameSavedMessage> new_frame_saved_channel_;
  ChannelSupport<AnalyticControlMessage> analytic_control_channel_;
  ChannelSupport<AnalyticControlResponseMessage> analytic_control_response_channel_;
  ChannelSupport<LicenseRequestMessage> license_request_channel_;
  ChannelSupport<LicenseResponseMessage> license_response_channel_;

  std::vector<std::unique_ptr<BrokerConnection>> broker_connections_;

  void send_heartbeat(const Heartbeat &heartbeat);
  void send_startup(const Startup &startup);
  void send_stream_status(const StreamStatus &stream_status);
  void send_telemetry(const ml::Telemetry &telemetry);
  void send_new_frame_saved(const NewFrameSaved &new_frame_saved);
  void send_analytic_control_response(const AnalyticControlResponse &analytic_control_response);
  void send_license_request(const LicenseRequest &license_request);
};
}