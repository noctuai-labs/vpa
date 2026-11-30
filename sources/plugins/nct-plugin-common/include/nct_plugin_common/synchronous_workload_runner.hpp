#pragma once

#include <nct_core/plugin/workload_runner.hpp>
#include <nct_administration/context.hpp>

namespace nct {

class SynchronousWorkloadRunner : public AWorkloadRunner {
 public:
  explicit SynchronousWorkloadRunner(const std::shared_ptr<ml::AWorkload> &workload,
                                     std::unique_ptr<IBufferFactory> &&buffer_factory)
      : AWorkloadRunner(workload, std::move(buffer_factory)), adm_context_(adm::Context::get_instance()){};

  void start() override;
  void stop() override;
  void clear() override;

  void submit_batch_buffer(GstBuffer *inbuf) override;

 private:
  const adm::Context &adm_context_;
  int subsequent_error_count_ = 0;
  constexpr static int MAX_SUBSEQUENT_ERROR_COUNT = 10;
};

}