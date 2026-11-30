//
// Created by mkuprowski on 21.02.2022.
//
#include <gtest/gtest.h>
#include <nct_kafka/kafka_handler.h>
#include <nct_core/log.hpp>
#include <fmt/format.h>

namespace nct::kafka {

class KafkaConnectorTests : public ::testing::Test {
 public:
  KafkaConnectorTests() {
    Log::warn("---------------------------------------------------------");
    Log::warn("IN ORDER TO PROPERLY CHECK THIS SCENARIO YOU SHOULD CHECK");
    Log::warn("THE KAFKA CLUSTER WITH SOME OTHER TOOL, LIKE CONDUCTOR.");
    Log::warn("---------------------------------------------------------");

    srand(time(NULL));
  }

 protected:
  static constexpr int SETTLE_TIME_SEC = 5;
  struct HistoryEntity {
    std::string topic;
    std::string key;
    std::string payload;

    bool operator==(const HistoryEntity &rhs) const {
      return payload == rhs.payload &&
          key == rhs.key &&
          topic == rhs.topic;
    }

    bool operator!=(const HistoryEntity &rhs) const {
      return !(rhs == *this);
    }
  };

  class TestSubscriber : public IKafkaConsumer {
   public:
    void consume_kafka_message(const RdKafka::Message &message, void *opaque) override {
      auto payload = std::string(static_cast<char *>(message.payload()));
      auto key = *(message.key());
      auto topic = message.topic_name();

      history.push_back(
          HistoryEntity{
              topic,
              key,
              payload
          });
    }

    std::vector<HistoryEntity> history;
  };

  void send_message(const std::string &topic, const std::string &key, const std::string &payload) {
    auto &kafka = KafkaHandler::get_instance();
    auto data = std::vector<char>(payload.begin(), payload.end());
    kafka.produce_message(topic, key, data);
  }
};

TEST_F(KafkaConnectorTests, CheckInitializationNotThrows) {
  EXPECT_NO_THROW(auto &kafka = KafkaHandler::get_instance());
}

TEST_F(KafkaConnectorTests, CheckMessageProducer) {
  auto &kafka = KafkaHandler::get_instance();
  auto payload = std::string("TEST12@#$#$%");
  auto data = std::vector<char>(payload.begin(), payload.end());

  EXPECT_NO_THROW(kafka.produce_message("test", "key", data));
}

TEST_F(KafkaConnectorTests, CheckMessageConsumer) {
  std::this_thread::sleep_for(std::chrono::seconds(SETTLE_TIME_SEC)); // Wait some time before running the test - to ensure that
  // all the messages from previous one were consumed.

  // given:
  auto &kafka = KafkaHandler::get_instance();
  auto subscriber = std::make_shared<TestSubscriber>();

  kafka.register_consumer("test_1", subscriber);

  auto p1 = fmt::format("data_{}", rand() % 100);
  auto p2 = fmt::format("data_{}", rand() % 100);
  auto p3 = fmt::format("data_{}", rand() % 100);
  // when:
  send_message("test_1", "key_1", p1); // Should be present in history
  send_message("test_2", "key_2", p2); // Should not be included in history
  send_message("test_1", "key_3", p3); // Also, should be present in history


  // then:
  std::this_thread::sleep_for(std::chrono::seconds(SETTLE_TIME_SEC)); // Give the test some time
  EXPECT_EQ(subscriber->history, std::vector<HistoryEntity>({
                                                                HistoryEntity{"test_1", "key_1", p1},
                                                                HistoryEntity{"test_1", "key_3", p3}
                                                            }));

//  teardown:
  kafka.unregister_consumer("test_1");
}

TEST_F(KafkaConnectorTests, CheckMessageConsumerMutlipleTopics) {
  std::this_thread::sleep_for(std::chrono::seconds(SETTLE_TIME_SEC)); // Wait some time before running the test - to ensure that
  // all the messages from previous one were consumed.

  // given:
  auto &kafka = KafkaHandler::get_instance();
  auto subscriber = std::make_shared<TestSubscriber>();

  kafka.register_consumer("test_3", subscriber);
  kafka.register_consumer("test_4", subscriber);

  auto p1 = fmt::format("data_{}", rand() % 100);
  auto p2 = fmt::format("data_{}", rand() % 100);
  auto p3 = fmt::format("data_{}", rand() % 100);

  // when:
  send_message("test_3", "key_1", p1); // Should be present in history
  send_message("test_4", "key_2", p2); // Should not be included in history
  send_message("test_3", "key_3", p3); // Also, should be present in history


  // then:
  std::this_thread::sleep_for(std::chrono::seconds(SETTLE_TIME_SEC)); // Give the test some time

  // NOW, important note Order between topics can be different from sending. The significant part is if the messages
  // within the same topic have preserved order.

  EXPECT_EQ(subscriber->history.size(), 3);
  EXPECT_NE(
      std::find(subscriber->history.begin(), subscriber->history.end(), HistoryEntity{"test_3", "key_1", p1}),
      subscriber->history.end());
  EXPECT_NE(
      std::find(subscriber->history.begin(), subscriber->history.end(), HistoryEntity{"test_4", "key_2", p2}),
      subscriber->history.end());
  EXPECT_NE(
      std::find(subscriber->history.begin(), subscriber->history.end(), HistoryEntity{"test_3", "key_3", p3}),
      subscriber->history.end());
  EXPECT_TRUE(
      std::distance(
          std::find(subscriber->history.begin(), subscriber->history.end(), HistoryEntity{"test_3", "key_1", p1}),
          std::find(subscriber->history.begin(), subscriber->history.end(), HistoryEntity{"test_3", "key_3", p3})
      ) > 0
  );

  kafka.unregister_consumer("test_3");
  kafka.unregister_consumer("test_4");
}

TEST_F(KafkaConnectorTests, CheckTopicMessageUnsubscribe) {
  std::this_thread::sleep_for(std::chrono::seconds(SETTLE_TIME_SEC)); // Wait some time before running the test - to ensure that
  // all the messages from previous one were consumed.

  // given:
  auto &kafka = KafkaHandler::get_instance();
  auto subscriber = std::make_shared<TestSubscriber>();

  kafka.register_consumer("test_5", subscriber);

  auto p1 = fmt::format("data_{}", rand() % 100);
  auto p2 = fmt::format("data_{}", rand() % 100);
  auto p3 = fmt::format("data_{}", rand() % 100);

  // when:
  send_message("test_5", "key_1", p1); // Should be present in history
  send_message("test_5", "key_2", p2); // Should not be included in history

  std::this_thread::sleep_for(std::chrono::seconds(SETTLE_TIME_SEC)); // Wait some time before running the test - to ensure that
  kafka.unregister_consumer("test_5");

  std::this_thread::sleep_for(std::chrono::seconds(SETTLE_TIME_SEC)); // Wait some time before running the test - to ensure that
  send_message("test_5", "key_3", p3); // Also, should be present in history


  // then:
  std::this_thread::sleep_for(std::chrono::seconds(SETTLE_TIME_SEC)); // Give the test some time

  EXPECT_EQ(subscriber->history.size(), 2);
  EXPECT_EQ(subscriber->history, std::vector<HistoryEntity>({
                                                                HistoryEntity{"test_5", "key_1", p1},
                                                                HistoryEntity{"test_5", "key_2", p2}
                                                            }
  ));
}

TEST_F(KafkaConnectorTests, CheckUnregisterThrowsOnUnknownTopic) {
  auto subscriber = std::make_shared<TestSubscriber>();

  auto &kafka = KafkaHandler::get_instance();
  EXPECT_THROW(kafka.unregister_consumer("unknown_topic"), KafkaError);
}
}