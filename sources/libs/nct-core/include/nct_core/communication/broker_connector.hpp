#pragma once
#include <functional>
#include <string>

namespace nct::communication {

struct RawMessage {
  std::vector<char> msg_bytes;
  std::string_view topic;
  std::string key;

  explicit RawMessage(const std::vector<char> &msg_bytes, const std::string_view &topic, const std::string &key) :
      msg_bytes(msg_bytes),
      topic(topic),
      key(key) {}

  explicit RawMessage(const std::string &payload_, const std::string &topic_, const std::string &key_) :
      topic(topic_),
      key(key_) {
    msg_bytes = std::vector<char>(payload_.data(), payload_.data() + payload_.size());
  }

  bool operator==(const RawMessage &rhs) const {
    return msg_bytes == rhs.msg_bytes &&
        topic == rhs.topic &&
        key == rhs.key;
  }

  bool operator!=(const RawMessage &rhs) const {
    return !(rhs == *this);
  }
};

using SubscriberID = uint32_t;

class IBrokerConnector {
 public:
  virtual ~IBrokerConnector() = default;
  virtual void publish(const RawMessage &message) const = 0;
  virtual void publish_sync(const RawMessage &message) const = 0;
  virtual void start() = 0;
  virtual void flush() = 0;

  [[nodiscard]] virtual SubscriberID subscribe(const std::string_view &topic,
                                               std::function<void(const RawMessage &)> on_message) = 0;
  virtual void unsubscribe(const SubscriberID &subscriber_id) = 0;
};

}