#pragma once
#include <string>
#include <nct_core/time.hpp>
#include <nct_core/serialization.hpp>

namespace nct::communication {

template <typename T>
class Message {
 public:
  explicit Message(const T &payload_) : payload(payload_) {}
  explicit Message(T &&payload_) : payload(std::move(payload_)) {}
  explicit Message(const T &payload_, const datetime::Timestamp &timestamp_)
      : payload(payload_), timestamp(timestamp_) {}
  explicit Message(const T &payload_, const datetime::Timestamp &timestamp_, const std::string &system_)
      : payload(payload_), timestamp(timestamp_), system(system_) {}
  explicit Message(T &&payload_, const datetime::Timestamp &timestamp_)
      : payload(std::move(payload_)), timestamp(timestamp_) {}
  explicit Message(T &&payload_, const datetime::Timestamp &timestamp_, const std::string &system_)
      : payload(std::move(payload_)), timestamp(timestamp_), system(system_) {}

  T payload;

  datetime::Timestamp timestamp = datetime::now();
  std::string system = "VPA";

  bool operator==(const Message &rhs) const {
    return std::tie(payload, timestamp, system) == std::tie(rhs.payload, rhs.timestamp, rhs.system);
  }

  bool operator!=(const Message &rhs) const { return !(rhs == *this); }
};

template <typename T, typename PayloadSerializerT>
class MessageSerializer : public Serializer<Message<T>> {
 public:
  Message<T> from_json(const nlohmann::json &json) const override {
    const auto &message_json = json[MESSAGE_FIELD_NAME];

    auto payload = payload_serializer_.from_json(message_json.at(PAYLOAD_FIELD_NAME));
    auto timestamp = timestamp_serializer_.from_json(message_json.at(TIMESTAMP_FIELD_NAME));
    auto system = message_json.at(SYSTEM_FIELD_NAME);

    return Message<T>(payload, timestamp);
  }

  nlohmann::json to_json(const Message<T> &object) const override {
    auto json = nlohmann::json();
    auto message_json = nlohmann::json();

    message_json[PAYLOAD_FIELD_NAME] = payload_serializer_.to_json(object.payload);
    message_json[TIMESTAMP_FIELD_NAME] = timestamp_serializer_.to_json(object.timestamp);
    message_json[SYSTEM_FIELD_NAME] = object.system;

    json[MESSAGE_FIELD_NAME] = message_json;
    return json;
  }

 private:
  PayloadSerializerT payload_serializer_;
  datetime::TimestampSerializer timestamp_serializer_;

  static constexpr std::string_view SYSTEM_FIELD_NAME = "system";
  static constexpr std::string_view TIMESTAMP_FIELD_NAME = "timestamp";
  static constexpr std::string_view PAYLOAD_FIELD_NAME = "payload";
  static constexpr std::string_view MESSAGE_FIELD_NAME = "message";
};
}