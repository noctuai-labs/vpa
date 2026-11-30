#pragma once

#include <rdkafkacpp.h>
#include <string>
namespace nct::kafka {
class IKafkaConsumer {
 public:
  IKafkaConsumer() = default;
  virtual ~IKafkaConsumer() = default;

  virtual void consume_kafka_message(const RdKafka::Message &message, void *opaque) = 0;
};
}
