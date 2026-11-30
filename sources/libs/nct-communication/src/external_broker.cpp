#include "nct_communication/external_broker.hpp"

#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct::communication {

constexpr std::string_view LOG_TAG_EXT = "ExternalAppBroker";

template <typename T>
void handle(const ChannelSupport<Message<T>> &channel_support, AppBroker &app_broker, const RawMessage &raw) {
  auto str = std::string(raw.msg_bytes.begin(),
                         raw.msg_bytes.end());  // TODO: Change interfaces that this line should be removed.
  try {
    auto message = channel_support.serializer->from_json_string(str);
    // Here there is a good moment to check if message actually comes from Nct backend.
    if (message.has_value()) {
      app_broker.publish(message->payload);
    } else {
      Log::error(LOG_TAG_EXT, fmt::format("Failed to deserialize message: {}", str));
    }
  } catch (const std::exception &exception) {
    Log::error(LOG_TAG_EXT, fmt::format("Failed to process message:\n\treason: [{}],\n\tmessage content: {}",
                                        exception.what(), str));
  }
}

ExternalBroker::ExternalBroker(std::unique_ptr<IBrokerConnector> &&connector, const BrokerTopics &topics)
    : connector_(std::move(connector)),
      heartbeat_channel_(topics.heartbeat, std::make_unique<HeartbeatMessageSerializer>()),
      poison_pill_channel_(topics.poison_pill, std::make_unique<PoisonPillMessageSerializer>()),
      startup_channel_(topics.startup, std::make_unique<StartupMessageSerializer>()),
      stream_status_channel_(topics.stream_status, std::make_unique<StreamStatusMessageSerializer>()),
      analytic_request_channel_(topics.analytic_request, std::make_unique<AnalyticRequestMessageSerializer>()),
      telemetry_channel_(topics.telemetry, std::make_unique<TelemetryMessageSerializer>()),
      new_frame_saved_channel_(topics.frame_saved, std::make_unique<NewFrameSavedMessageSerializer>()),
      analytic_control_channel_(topics.analytic_control, std::make_unique<AnalyticControlMessageSerializer>()),
      analytic_control_response_channel_(topics.analytic_control_response,
                                         std::make_unique<AnalyticControlResponseMessageSerializer>()),
      license_request_channel_(topics.license_request, std::make_unique<LicenseRequestMessageSerializer>()),
      license_response_channel_(topics.license_response, std::make_unique<LicenseResponseMessageSerializer>()) {
  auto &app_broker = AppBroker::get_instance();

  broker_connections_.emplace_back(std::make_unique<BrokerConnection>(
      app_broker.on_heartbeat([this](const Heartbeat &heartbeat) { send_heartbeat(heartbeat); })));

  broker_connections_.emplace_back(std::make_unique<BrokerConnection>(
      app_broker.on_startup([this](const Startup &startup) { send_startup(startup); })));

  broker_connections_.emplace_back(std::make_unique<BrokerConnection>(
      app_broker.on_stream_status([this](const StreamStatus &stream_status) { send_stream_status(stream_status); })));

  broker_connections_.emplace_back(std::make_unique<BrokerConnection>(
      app_broker.on_telemetry([this](const ml::Telemetry &telemetry) { send_telemetry(telemetry); })));

  broker_connections_.emplace_back(std::make_unique<BrokerConnection>(app_broker.on_new_frame_saved(
      [this](const NewFrameSaved &new_frame_saved) { send_new_frame_saved(new_frame_saved); })));

  broker_connections_.emplace_back(std::make_unique<BrokerConnection>(
      app_broker.on_analytic_control_response([this](const AnalyticControlResponse &analytic_control_response) {
        send_analytic_control_response(analytic_control_response);
      })));

  broker_connections_.emplace_back(std::make_unique<BrokerConnection>(app_broker.on_license_request(
      [this](const LicenseRequest &license_request) { send_license_request(license_request); })));

  analytic_request_channel_.subscriber_id = connector_->subscribe(
      topics.analytic_request,
      [this, &app_broker](const RawMessage &raw) { handle(analytic_request_channel_, app_broker, raw); });

  poison_pill_channel_.subscriber_id = connector_->subscribe(
      topics.poison_pill,
      [this, &app_broker](const RawMessage &raw) { handle(poison_pill_channel_, app_broker, raw); });

  analytic_control_channel_.subscriber_id = connector_->subscribe(
      topics.analytic_control,
      [this, &app_broker](const RawMessage &raw) { handle(analytic_control_channel_, app_broker, raw); });

  license_response_channel_.subscriber_id = connector_->subscribe(
      topics.license_response,
      [this, &app_broker](const RawMessage &raw) { handle(license_response_channel_, app_broker, raw); });

  connector_->start();
}

void ExternalBroker::send_heartbeat(const Heartbeat &heartbeat) {
  Log::trace(LOG_TAG_EXT, "Sending heartbeat message: {}");

  const auto msg = HeartbeatMessage(heartbeat);
  const auto serialized = heartbeat_channel_.serializer->to_json_string(msg);
  const auto &app_id = msg.payload.app_id;

  connector_->publish(
      RawMessage(std::vector<char>(serialized.begin(), serialized.end()), heartbeat_channel_.topic, app_id));
}

void ExternalBroker::send_startup(const Startup &startup) {
  Log::trace(LOG_TAG_EXT, "Sending startup message: {}");

  const auto msg = StartupMessage(startup);
  const auto serialized = startup_channel_.serializer->to_json_string(msg);
  const auto &app_uuid = msg.payload.app_uuid;

  connector_->publish(
      RawMessage(std::vector<char>(serialized.begin(), serialized.end()), startup_channel_.topic, app_uuid));
}

void ExternalBroker::send_stream_status(const StreamStatus &stream_status) {
  Log::trace(LOG_TAG_EXT, "Sending stream status message");
  static const std::set statuses_to_publish{StreamState::CONNECTED, StreamState::CONNECTING, StreamState::REMOVED};

  if (statuses_to_publish.contains(stream_status.status)) {
    const auto msg = StreamStatusMessage(stream_status);
    const auto serialized = stream_status_channel_.serializer->to_json_string(msg);
    const auto &stream_uuid = msg.payload.stream_uuid;

    connector_->publish(
        RawMessage(std::vector<char>(serialized.begin(), serialized.end()), stream_status_channel_.topic, stream_uuid));
  }
}

void ExternalBroker::send_telemetry(const ml::Telemetry &telemetry) {
  Log::trace(LOG_TAG_EXT, "Sending telemetry message: {}");

  const auto msg = TelemetryMessage(telemetry);
  const auto serialized = telemetry_channel_.serializer->to_json_string(msg);
  const auto &stream_uuid = msg.payload.stream_id;

  connector_->publish(
      RawMessage(std::vector<char>(serialized.begin(), serialized.end()), telemetry_channel_.topic, stream_uuid));
}

void ExternalBroker::send_new_frame_saved(const NewFrameSaved &new_frame_saved) {
  Log::trace(LOG_TAG_EXT, fmt::format("Sending new frame message: {}", new_frame_saved));

  const auto msg = NewFrameSavedMessage(new_frame_saved);
  const auto serialized = new_frame_saved_channel_.serializer->to_json_string(msg);
  const auto &stream_id = msg.payload.stream_id;

  connector_->publish(
      RawMessage(std::vector<char>(serialized.begin(), serialized.end()), new_frame_saved_channel_.topic, stream_id));
}

void ExternalBroker::send_analytic_control_response(const AnalyticControlResponse &analytic_control_response) {
  Log::trace(LOG_TAG_EXT, fmt::format("Sending analytic control response: {}", analytic_control_response));

  const auto msg = AnalyticControlResponseMessage(analytic_control_response);
  const auto serialized = analytic_control_response_channel_.serializer->to_json_string(msg);
  const auto &app_id = msg.payload.app_id;

  connector_->publish(RawMessage(std::vector<char>(serialized.begin(), serialized.end()),
                                 analytic_control_response_channel_.topic, app_id));
}

void ExternalBroker::send_license_request(const LicenseRequest &license_request) {
  Log::trace(LOG_TAG_EXT, fmt::format("Sending license request : {}", license_request));

  const auto msg = LicenseRequestMessage(license_request);
  const auto serialized = license_request_channel_.serializer->to_json_string(msg);
  const auto &app_id = msg.payload.app_id;

  connector_->publish(
      RawMessage(std::vector<char>(serialized.begin(), serialized.end()), license_request_channel_.topic, app_id));
}

void ExternalBroker::flush() { connector_->flush(); }

}