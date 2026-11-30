#pragma once

#include <nct_core/plugin/workload_runner.hpp>

#include <thread>
#include <atomic>
#include <boost/lockfree/spsc_queue.hpp>
#include <gst/gstpad.h>

namespace nct {

class AsynchronousWorkloadRunner : public AWorkloadRunner {
 public:
  explicit AsynchronousWorkloadRunner(const std::shared_ptr<ml::AWorkload> &workload,
                                      std::unique_ptr<IBufferFactory> &&buffer_factory, GstPad *src_pad)
      : AWorkloadRunner(workload, std::move(buffer_factory)), src_pad(src_pad) {}

  void start() override;
  void stop() override;
  void clear() override;

  void submit_batch_buffer(GstBuffer *inbuf) override;

 private:
  GstPad *src_pad = nullptr;
  boost::lockfree::spsc_queue<GstBuffer *, boost::lockfree::capacity<100>> queue;
  std::atomic<bool> is_running = false;
  std::atomic<int> queue_size = 0;
  std::thread worker_thread;

  void process_queue();
};
}
