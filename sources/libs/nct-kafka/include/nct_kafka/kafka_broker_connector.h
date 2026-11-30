#pragma once
#include "kafka_consumer.h"
#include "kafka_handler.h"

#include "nct_core/communication/broker_connector.hpp"
#include <map>
#include <memory>

namespace nct::communication {

class GeneralSubscriber : public kafka::IKafkaConsumer {
 public:
  void consume_kafka_message(const RdKafka::Message &message, void *opaque) override;

  SubscriberID register_consumer(const std::string_view &topic, std::function<void(const RawMessage &)> on_message);
  void unregister_consumer(SubscriberID subscriber_id);

  [[nodiscard]] bool has_topic(const std::string &topic);
  [[nodiscard]] int num_callbacks(const std::string &topic);
  [[nodiscard]] std::string get_topic_for_listener(SubscriberID subscriber_id);

 private:
  struct RawCallbackEntity {
    SubscriberID subscriber_id;
    std::function<void(const RawMessage &)> callback;
  };

  SubscriberID next_id = 0;
  std::map<std::string, std::vector<RawCallbackEntity>> callbacks_;
  std::map<SubscriberID, std::string> registered_topics_;
};

class KafkaBrokerConnectorV2 : public IBrokerConnector {
 public:
  explicit KafkaBrokerConnectorV2(const std::optional<std::string> &group_id = std::nullopt);

  void start() override;
  void publish(const RawMessage &message) const override;
  void publish_sync(const RawMessage &message) const override;
  SubscriberID subscribe(const std::string_view &topic, std::function<void(const RawMessage &)> on_message) override;
  void unsubscribe(const SubscriberID &subscriber_id) override;
  void flush() override;

 private:
  KafkaSettings settings_;
  std::shared_ptr<GeneralSubscriber> general_subscriber_;
  std::unique_ptr<KafkaHandler> kafka_handler_;
};

}