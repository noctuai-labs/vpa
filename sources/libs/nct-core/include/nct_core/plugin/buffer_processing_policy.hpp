#pragma once

#include <cstdint>
#include "nct_core/time.hpp"

namespace nct {

class IBufferProcessingPolicy {
 public:
  virtual ~IBufferProcessingPolicy() = default;

  [[nodiscard]] virtual bool should_process_current_buffer() const = 0;
  virtual void next(const datetime::Timestamp& timestamp) = 0;
};

class SequenceBufferProcessingPolicy : public IBufferProcessingPolicy {
 public:
  explicit SequenceBufferProcessingPolicy(uint64_t processing_interval = 1) :
      processing_interval(processing_interval) {}
  ~SequenceBufferProcessingPolicy() override = default;

  [[nodiscard]] bool should_process_current_buffer() const override;
  void next(const datetime::Timestamp& timestamp) override;
 private:
  uint64_t processing_interval = 1;
  uint64_t current_buffer_no = 0;
};

class ProcessEveryBufferPolicy : public IBufferProcessingPolicy {
 public:
  [[nodiscard]] bool should_process_current_buffer() const override;
  void next(const datetime::Timestamp& timestamp) override;
};
}