#include "nct_kafka/kafka_handler.h"
#include "nct_kafka/kafka_settings.hpp"
#include <nct_core/log.hpp>
#include <nct_core/utils/env.hpp>

#include <string>
#include <algorithm>
#include <fmt/format.h>

namespace nct {

constexpr std::string_view LOG_TAG = "KafkaHandler";

constexpr std::string_view BOOSTRAP_SERVERS_ENV_NAME =
    "BOOTSTRAP_SERVERS_ENV";  // name consistent with Java's environment
constexpr std::string_view BOOSTRAP_SERVERS_EMPTY = "";

constexpr std::string_view BOOTSTRAP_SERVERS_CONFIG = "bootstrap.servers";
constexpr std::string_view GROUP_ID_CONFIG = "group.id";
constexpr std::string_view AUTO_RESET_CONFIG = "auto.offset.reset";
constexpr std::string_view AUTO_RESET_CONFIG_LATEST_VAL = "latest";

constexpr int CONSUMER_TIMEOUT_MS = 100;
constexpr int PRODUCER_EMPTY_QUEUE_TIMEOUT_MS = 20;
constexpr int PRODUCER_RETRY_POLL_TIMEOUT_MS = 200;
constexpr int PRODUCER_FLUSH_TIMEOUT_MS = 1000;
constexpr int THREAD_PRODUCER_WAIT_DELAY_MS = 300;
constexpr int THREAD_PRODUCER_WAIT_TIMEOUT_MS = THREAD_PRODUCER_WAIT_DELAY_MS * 5;

KafkaHandler::KafkaHandler(const KafkaSettings &settings) : settings(settings) { Initialize(); }

void log_published_message(const std::string &topic, const std::string &key, const std::vector<char> &payload) {
  std::string_view message_content(payload.data(), payload.size());
  Log::trace(LOG_TAG,
             fmt::format("Message size of {} sent to topic {}. Content: {}", payload.size(), topic, message_content));
}

void KafkaHandler::create_global_config() {
  std::string error;
  pConfiguration = std::unique_ptr<RdKafka::Conf>(RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL));

  auto bootstrap_servers = EnvProvider::get(BOOSTRAP_SERVERS_ENV_NAME.data(), BOOSTRAP_SERVERS_EMPTY.data());
  if (BOOSTRAP_SERVERS_EMPTY == bootstrap_servers) {
    Log::warn(LOG_TAG, fmt::format("Environment variable {} is empty. Is can be used only in VPA offline mode",
                                   BOOSTRAP_SERVERS_ENV_NAME));
  }

  if (!settings.group_id.has_value()) {
    settings.group_id = "default";
  }

  Log::info(LOG_TAG, fmt::format("Boostrap servers: {}, group_id: {}", bootstrap_servers, *settings.group_id));

  if (pConfiguration->set(BOOTSTRAP_SERVERS_CONFIG.data(), bootstrap_servers, error) != RdKafka::Conf::CONF_OK)
    throw(KafkaConfigException(BOOTSTRAP_SERVERS_CONFIG.data()));

  if (pConfiguration->set(GROUP_ID_CONFIG.data(), *settings.group_id, error) != RdKafka::Conf::CONF_OK)
    throw(KafkaConfigException(GROUP_ID_CONFIG.data()));

  if (pConfiguration->set(AUTO_RESET_CONFIG.data(), AUTO_RESET_CONFIG_LATEST_VAL.data(), error) !=
      RdKafka::Conf::CONF_OK)
    throw(KafkaConfigException(AUTO_RESET_CONFIG.data()));
}

void KafkaHandler::produce_message(std::string topicName, std::string key, const std::vector<char> &payload) {
  Log::debug(LOG_TAG, fmt::format("Enqueued: {} bytes to topic: {}, key: {}", payload.size(), topicName, key));
  std::lock_guard<std::mutex> local_lock(produce_mutex_);
  productionQueue.emplace(topicName, key, payload.cbegin(), payload.cend());
}

void KafkaHandler::create_producer() {
  std::string error;
  pProducer = std::unique_ptr<RdKafka::Producer>(RdKafka::Producer::create(pConfiguration.get(), error));
  if (pProducer == nullptr) {
    throw KafkaError(fmt::format("Could not create producer, reason: {}", error));
  }
  Log::info(LOG_TAG, fmt::format("Created producer [{}]", pProducer->name()));
}

void KafkaHandler::register_consumer(const std::string &topic, const std::shared_ptr<kafka::IKafkaConsumer> &consumer) {
  auto iter = subscribers.find(topic);

  if (iter == subscribers.end()) {
    std::vector<std::string> topicList;
    pConsumer->subscription(topicList);
    topicList.push_back(topic);
    Log::debug(LOG_TAG, fmt::format("Added subscriber to Kafka topic: {}", topic));
    // This causes rebalance to be called, but I don't see any other way of changing the list of subscribed topics in
    // this API
    pConsumer->subscribe(topicList);
  } else {
    throw KafkaError(fmt::format("Kafka listener for topic: {} already exists", topic));
  }

  subscribers[topic] = consumer;
}

void KafkaHandler::unregister_consumer(const std::string &topic) {
  // Remove the subscriber
  auto subscriber = subscribers.find(topic);
  if (subscriber == subscribers.end()) {
    throw KafkaError(fmt::format("Could not unregister handler consumer for topic: {} - not registered.", topic));
  }
  subscribers.erase(subscriber);
  if (subscribers.empty()) Log::debug(LOG_TAG, fmt::format("No more subscribers left after unregister!", topic));

  // Remove topic from Kafka Handler
  std::vector<std::string> topics;
  pConsumer->subscription(topics);
  auto topics_remove_it = std::remove(topics.begin(), topics.end(), topic);
  topics.erase(topics_remove_it);
  Log::debug(LOG_TAG, fmt::format("Unsubscribing from Kafka topic: {}", topic));
  pConsumer->subscribe(topics);
}

void KafkaHandler::run_consumer_thread() {
  while (keepAlive.load()) {
    Log::trace(LOG_TAG, "Kafka consumer thread alive, now polling...");
    auto msg = std::shared_ptr<RdKafka::Message>(pConsumer->consume(CONSUMER_TIMEOUT_MS));
    std::vector<std::string> subscribtions;
    pConsumer->subscription(subscribtions);
    if (subscribtions.empty()) Log::warn(LOG_TAG, "There are no subscriptions active in Kafka consumer!");
    if (msg->err() == RdKafka::ERR__TIMED_OUT) {
      Log::trace(LOG_TAG, fmt::format("Failed to retrieve message - Timed out! Reason: {}", msg->errstr()));
      continue;
    }

    if (msg->err() == RdKafka::ERR_UNKNOWN_TOPIC_OR_PART) {
      Log::critical(LOG_TAG, fmt::format("Failed to retrieve messages, reason: {}", msg->errstr()));
      continue;
    }

    if (msg->err() != RdKafka::ERR_NO_ERROR) {
      Log::warn(LOG_TAG, fmt::format("Failed to retrieve message, reason: {}", msg->errstr()));
      continue;
    }

    auto topic = msg->topic_name();
    auto payload = static_cast<char *>(msg->payload());
    std::string_view message_content(payload, msg->len());
    Log::debug(LOG_TAG, fmt::format("Received message: {}", message_content));
    auto subscriber_it = subscribers.find(topic);
    if (subscriber_it != subscribers.end()) {
      Log::debug(LOG_TAG, fmt::format("Consuming message on topic: {}", topic));
      try {
        std::thread([subscriber_it, msg]() { (subscriber_it->second)->consume_kafka_message(*msg, nullptr); }).detach();
      } catch (...) {
        Log::error(LOG_TAG, "Failed to consume Kafka Message - unknown error");
      }
      Log::debug(LOG_TAG, fmt::format("Finished consuming a message on topic: {}", topic));
    } else {
      Log::warn(LOG_TAG,
                fmt::format("Invalid message received. No way to handle the message - missing subscriber for topic: {}",
                            topic));
    }
  }

  Log::debug(LOG_TAG, fmt::format("Closing Kafka Consumer"));
  pConsumer->close();
}

void KafkaHandler::Initialize() {
  Log::info(LOG_TAG, fmt::format("Initializing Kafka handler, Librdkafka version: {}", RdKafka::version_str()));

  create_global_config();
  if (pConfiguration == nullptr) throw(KafkaConfigException("Global config creation failed"));
  create_producer();
  create_consumer();
}

void KafkaHandler::start() {
  pConsumerThread = std::async(std::launch::async, &KafkaHandler::run_consumer_thread, this);
  pProducerThread = std::async(std::launch::async, &KafkaHandler::run_producer_thread, this);
}

bool KafkaHandler::create_consumer() {
  std::string error;
  pConsumer = std::unique_ptr<RdKafka::KafkaConsumer>(RdKafka::KafkaConsumer::create(pConfiguration.get(), error));
  if (pConsumer == nullptr) {
    Log::error(LOG_TAG, fmt::format("Could not create consumer, reason: {}.", error));
    return false;
  }

  Log::info(LOG_TAG, fmt::format("Created consumer: {}.", pConsumer->name()));
  return true;
}

void KafkaHandler::run_producer_thread() {
  while (keepAlive.load()) {
    auto message = get_next_message_to_send();
    if (!message) {
      pProducer->poll(PRODUCER_EMPTY_QUEUE_TIMEOUT_MS);
      continue;
    }

    Log::debug(LOG_TAG, fmt::format("Received message on production queue within producer thread on topic: {}, size: "
                                    "{}. Attempting to produce.",
                                    message->topic, message->payload.size()));

    for (auto attempt = 0; attempt < settings.max_retries; attempt++) {
      auto result = pProducer->produce(message->topic, RdKafka::Topic::PARTITION_UA, RdKafka::Producer::RK_MSG_COPY,
                                       (void *)message->payload.data(), message->payload.size(), message->key.data(),
                                       message->key.length(), 0, nullptr);
      if (result == RdKafka::ERR_NO_ERROR) {
        log_published_message(message->topic, message->key, message->payload);
        break;
      }

      Log::debug(LOG_TAG, fmt::format("Attempt to resend message ({} of {} times)", attempt, settings.max_retries));
      if (result == RdKafka::ERR__QUEUE_FULL) {
        pProducer->poll(PRODUCER_RETRY_POLL_TIMEOUT_MS);
        continue;
      }

      Log::error(LOG_TAG, fmt::format("Could not produce message to topic: {}, msg size: {}, reason: {}",
                                      message->topic, message->payload.size(), result));
    }
  }

  pProducer->flush(PRODUCER_FLUSH_TIMEOUT_MS);
  Log::debug(LOG_TAG, "Producer flush after breaking the loop, is keepAlive still set to true?");
  if (pProducer->outq_len() > 0) {
    Log::error(LOG_TAG, fmt::format("Failed to deliver: {} messages", pProducer->outq_len()));
  }

  Log::info(LOG_TAG, "Stopped producer thread");
}

KafkaHandler::~KafkaHandler() {
  Log::info("Kafka handler is destructing!");
  flush();
  keepAlive = false;
  if (pConsumerThread.valid()) {
    pConsumerThread.get();
  }
  if (pProducerThread.valid()) {
    pProducerThread.get();
  }
}

void KafkaHandler::produce_message_sync(const std::string &topic, const std::string &key,
                                        const std::vector<char> &payload) {
  const auto produce_error_code =
      pProducer->produce(topic, RdKafka::Topic::PARTITION_UA, RdKafka::Producer::RK_MSG_COPY, (void *)(payload.data()),
                         payload.size(), key.data(), key.length(), 0, nullptr);

  if (produce_error_code != RdKafka::ERR_NO_ERROR) {
    Log::error(LOG_TAG,
               fmt::format("Synchronous message publish failed {}, produce error code: {}", produce_error_code));
    return;
  }

  const auto flush_error_code = pProducer->flush(PRODUCER_FLUSH_TIMEOUT_MS);

  if (flush_error_code != RdKafka::ERR_NO_ERROR) {
    Log::error(LOG_TAG, fmt::format("Synchronous message publish failed, flush error code: {}", flush_error_code));
    return;
  }
  log_published_message(topic, key, payload);
}
void KafkaHandler::flush() {
  Log::debug(LOG_TAG, "Commencing kafka flush...");
  std::chrono::milliseconds elapsed_time(0);

  while (!productionQueue.empty() && keepAlive && elapsed_time.count() < THREAD_PRODUCER_WAIT_TIMEOUT_MS) {
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(std::chrono::milliseconds(THREAD_PRODUCER_WAIT_DELAY_MS));
    elapsed_time += std::chrono::duration_cast<std::chrono::milliseconds>(begin - std::chrono::steady_clock::now());
  }

  pProducer->flush(PRODUCER_FLUSH_TIMEOUT_MS);
}

std::optional<KafkaMessage> KafkaHandler::get_next_message_to_send() {
  std::lock_guard<std::mutex> local_lock(produce_mutex_);

  if (productionQueue.empty()) return std::nullopt;

  auto message = productionQueue.front();
  productionQueue.pop();

  return message;
}

KafkaMessage::KafkaMessage(const std::string &topic, const std::string &key, PayloadData::const_iterator begin,
                           PayloadData::const_iterator end)
    : topic(topic), key(key), payload(begin, end) {}

KafkaMessage::KafkaMessage(std::string &&topic, std::string &&key, PayloadData &&payload)
    : topic(std::move(topic)), key(std::move(key)), payload(std::move(payload)) {}

}