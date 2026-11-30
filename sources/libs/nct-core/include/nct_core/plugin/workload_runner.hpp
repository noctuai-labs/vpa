#pragma once

#include "nct_core/exceptions.hpp"
#include "nct_core/batch_buffer.hpp"
#include "nct_core/plugin/workload.hpp"
#include "nct_core/plugin/buffer_factory.hpp"

#include <memory>
#include <utility>
#include <atomic>

namespace nct {

enum class ProcessingStatus { OK, FAILED };

class AWorkloadRunner {
 public:
  explicit AWorkloadRunner(std::shared_ptr<ml::AWorkload> workload, std::unique_ptr<IBufferFactory> &&buffer_factory)
      : workload(std::move(workload)), buffer_factory(std::move(buffer_factory)) {}
  virtual ~AWorkloadRunner() = default;

  [[nodiscard]] ProcessingStatus get_processing_status() const { return last_processing_status.load(); };
  virtual void submit_batch_buffer(GstBuffer *inbuf) = 0;

  virtual void start() = 0;
  virtual void stop() = 0;
  virtual void clear() = 0;

 protected:
  std::shared_ptr<ml::AWorkload> workload;
  std::unique_ptr<IBufferFactory> buffer_factory;
  std::atomic<ProcessingStatus> last_processing_status = ProcessingStatus::OK;
};

}