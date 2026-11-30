#pragma once

#include <rdkafkacpp.h>
#include "kafka_consumer.h"
#include "kafka_settings.hpp"

#include <nct_core/exceptions.hpp>

#include <memory>
#include <map>
#include <string>
#include <iostream>
#include <future>
#include <queue>
#include <mutex>
#include <condition_variable>

namespace nct {

using PayloadData = std::vector<char>;
struct KafkaMessage {
  std::string topic;
  std::string key;
  PayloadData payload;

  explicit KafkaMessage(const std::string &topic, const std::string &key, PayloadData::const_iterator payload_begin,
                        PayloadData::const_iterator payload_end);
  explicit KafkaMessage(std::string &&topic, std::string &&key, PayloadData &&payload);
};

class KafkaHandler {
 public:
  explicit KafkaHandler(const KafkaSettings &settings);
  ~KafkaHandler();

  void start();
  void produce_message(std::string topicName, std::string key, const std::vector<char> &payload);
  void produce_message_sync(const std::string &topic, const std::string &key, const std::vector<char> &payload);
  void register_consumer(const std::string &topic, const std::shared_ptr<kafka::IKafkaConsumer> &consumer);
  void unregister_consumer(const std::string &topic);
  void flush();

 private:
  void Initialize();

  void create_global_config();
  void create_producer();
  bool create_consumer();
  void run_consumer_thread();
  void run_producer_thread();

  std::optional<KafkaMessage> get_next_message_to_send();

  std::unique_ptr<RdKafka::Conf> pConfiguration{nullptr};
  std::unique_ptr<RdKafka::Producer> pProducer{nullptr};
  std::unique_ptr<RdKafka::KafkaConsumer> pConsumer{nullptr};
  std::map<std::string, std::shared_ptr<kafka::IKafkaConsumer>, std::less<>> subscribers;
  std::queue<KafkaMessage> productionQueue;
  std::future<void> pProducerThread;
  std::future<void> pConsumerThread;
  std::atomic<bool> keepAlive = true;
  KafkaSettings settings;
  std::mutex produce_mutex_;
};

class KafkaError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class KafkaConfigException : public KafkaError {
 public:
  explicit KafkaConfigException(const std::string &property)
      : KafkaError(std::string("Configuration error in: ") + property){};
};

}