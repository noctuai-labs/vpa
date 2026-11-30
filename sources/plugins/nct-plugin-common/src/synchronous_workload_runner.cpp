#include "nct_plugin_common/synchronous_workload_runner.hpp"
#include "performance_monitoring.hpp"
#include "logging.hpp"

namespace nct {

constexpr std::string_view LOG_TAG = "SyncWorkloadRunner";

void SynchronousWorkloadRunner::submit_batch_buffer(GstBuffer *buffer) {
  try {
    auto batch_buffer = buffer_factory->create(buffer);

    if (batch_buffer->get_batch_size() == 0) return;
    workload->enrich_buffer(*batch_buffer);
    subsequent_error_count_ = 0;
  } catch (const std::exception &error) {
    subsequent_error_count_++;
    Log::error(LOG_TAG, fmt::format("[Plugin: {}] encountered error: {}, Subsequent error count: {}", workload->name,
                                    error.what(), subsequent_error_count_));

    if (subsequent_error_count_ > MAX_SUBSEQUENT_ERROR_COUNT) {
      Log::error(LOG_TAG,
                 fmt::format("Failed processing a buffer [plugin: {}]. Reached maximum error count. Fatal error.",
                             workload->name));
      abort();
    }
  }

  report_performance_metrics_if_available(*workload);
}

void SynchronousWorkloadRunner::start() {}
void SynchronousWorkloadRunner::stop() {}
void SynchronousWorkloadRunner::clear() {}

}