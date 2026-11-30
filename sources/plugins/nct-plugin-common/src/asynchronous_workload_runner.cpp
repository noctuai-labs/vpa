#include "nct_plugin_common/asynchronous_workload_runner.hpp"
#include "performance_monitoring.hpp"
#include "logging.hpp"

namespace nct {

constexpr std::string_view LOG_TAG = "AsyncWorkloadRunner";

void AsynchronousWorkloadRunner::submit_batch_buffer(GstBuffer *inbuf) {
  Log::debug(LOG_TAG,
             fmt::format("Submitting batch buffer for processing [{}], Current queue size: {}",
                         workload->name,
                         queue_size));

  queue.push(inbuf);
  queue_size++;
}

void AsynchronousWorkloadRunner::process_queue() {
  GstBuffer *buffer;

  while (queue.pop(buffer)) {
    queue_size--;
    try {
      auto batch_buffer = buffer_factory->create(buffer);

      if (batch_buffer->get_batch_size() == 0) continue;
      workload->enrich_buffer(*batch_buffer);
    } catch (const std::exception& error) {
      Log::error(LOG_TAG, fmt::format("Failed processing a buffer. Dropping entire thing, error: {}", error.what()));
      gst_buffer_unref(buffer);
      return;
    }

    auto push_state = gst_pad_push(src_pad, buffer);
    if (push_state != GstFlowReturn::GST_FLOW_OK) {
      last_processing_status = ProcessingStatus::FAILED;
    } else {
      report_performance_metrics_if_available(*workload);
    }
  }
}

void AsynchronousWorkloadRunner::start() {
  auto frame_processing_lambda = [this]() {
    while (is_running) {
      process_queue();
    }
  };

  is_running = true;
  worker_thread = std::thread(frame_processing_lambda);
}

void AsynchronousWorkloadRunner::stop() {
  is_running = false;
  worker_thread.join();
}

void AsynchronousWorkloadRunner::clear() {
  GstBuffer *buffer;

  while (queue.pop(buffer)) {
    gst_pad_push(src_pad, buffer);
  }
}

}