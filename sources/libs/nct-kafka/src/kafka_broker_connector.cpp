#include "nct_kafka/kafka_broker_connector.h"
#include "nct_kafka/kafka_handler.h"
#include "nct_kafka/kafka_consumer.h"

#include <nct_core/log.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <fmt/format.h>

namespace nct::communication {

const std::string CONFIG_FILE_PATH = "/opt/noctuai/config/kafka.json";
constexpr std::string_view LOG_TAG = "KafkaConnector";

KafkaSettings read_settings() {
  static KafkaSettingsSerializer serializer;
  auto serialized = Filesystem::read_string(CONFIG_FILE_PATH);

  auto deserialized = serializer.from_json_string(serialized);
  if (deserialized.has_value()) {
    return *deserialized;
  }

  throw NoctuaiError("Kafka configuration is invalid");
}

void GeneralSubscriber::consume_kafka_message(const RdKafka::Message &message, void *opaque) {
  const auto &topic = message.topic_name();

  auto payload = static_cast<char *>(message.payload());
  std::vector<char> data(payload, payload + message.len());

  if (data.empty()) {
    Log::info("Received message with empty payload. Skipping");
    return;
  }

  auto key = (message.key_len() > 0) ? *(message.key()) : "";

  auto &callbacks = callbacks_[topic];
  auto raw_message = RawMessage(data, topic.data(), key);

  Log::debug(LOG_TAG, fmt::format("synchronous processing kafka message among {} callbacks.", callbacks.size()));
  std::for_each(callbacks.begin(), callbacks.end(), [&raw_message](RawCallbackEntity &entity) {
    try {
      entity.callback(raw_message);
    } catch (const std::exception &ex) {
      Log::error(LOG_TAG, fmt::format("Failed to process incoming message - reason: {}", ex.what()));
    }
  });
}

SubscriberID GeneralSubscriber::register_consumer(const std::string_view &topic,
                                                  std::function<void(const RawMessage &)> on_message) {
  auto callback_id = next_id++;

  callbacks_[std::string(topic)].push_back(RawCallbackEntity{callback_id, on_message});

  registered_topics_[callback_id] = std::string(topic);
  return callback_id;
}

void GeneralSubscriber::unregister_consumer(SubscriberID subscriber_id) {
  auto topic_it = registered_topics_.find(subscriber_id);

  if (topic_it == registered_topics_.end()) {
    // TODO: error
    return;
  }
  auto &callbacks = callbacks_[topic_it->second];

  auto callback_it = std::find_if(callbacks.begin(), callbacks.end(), [&subscriber_id](const RawCallbackEntity &item) {
    return item.subscriber_id == subscriber_id;
  });
  callbacks.erase(callback_it);
}

bool GeneralSubscriber::has_topic(const std::string &topic) { return callbacks_.find(topic) != callbacks_.end(); }

int GeneralSubscriber::num_callbacks(const std::string &topic) {
  auto it = callbacks_.find(topic);

  return (it != callbacks_.end()) ? it->second.size() : 0;
}

std::string GeneralSubscriber::get_topic_for_listener(SubscriberID subscriber_id) {
  return registered_topics_[subscriber_id];
}

KafkaBrokerConnectorV2::KafkaBrokerConnectorV2(const std::optional<std::string> &group_id)
    : settings_(read_settings()) {
  if (group_id.has_value()) {
    settings_.group_id = group_id;
  }

  kafka_handler_ = std::make_unique<KafkaHandler>(settings_);
  general_subscriber_ = std::make_shared<GeneralSubscriber>();
}

void KafkaBrokerConnectorV2::publish(const RawMessage &message) const {
  kafka_handler_->produce_message(std::string(message.topic), message.key, message.msg_bytes);
}

void KafkaBrokerConnectorV2::publish_sync(const RawMessage &message) const {
  kafka_handler_->produce_message_sync(std::string(message.topic), message.key, message.msg_bytes);
}

SubscriberID KafkaBrokerConnectorV2::subscribe(const std::string_view &topic,
                                               std::function<void(const RawMessage &)> on_message) {
  if (!general_subscriber_->has_topic(std::string(topic))) {
    kafka_handler_->register_consumer(std::string(topic), general_subscriber_);
  }

  return general_subscriber_->register_consumer(topic, on_message);
}

void KafkaBrokerConnectorV2::unsubscribe(const SubscriberID &subscriber_id) {
  const auto topic = general_subscriber_->get_topic_for_listener(subscriber_id);
  general_subscriber_->unregister_consumer(subscriber_id);

  if (general_subscriber_->num_callbacks(topic)) {
    kafka_handler_->unregister_consumer(topic);
  }
}

void KafkaBrokerConnectorV2::start() { kafka_handler_->start(); }
void KafkaBrokerConnectorV2::flush() { kafka_handler_->flush(); }
}