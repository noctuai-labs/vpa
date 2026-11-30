#include "video_processing/communication/batch_total_latency_handler.h"
#include "logging.hpp"
#include <nct_core/time.hpp>
#include <nct_communication/broker.hpp>
#include <nct_communication/observability_messages.hpp>

namespace nct::communication {

namespace {
constexpr std::string_view OBSERVABILITY_TAG = "AllAnalytics";
}

void BatchTotalLatencyHandler::operator()(const IBatchBuffer &batch_buffer) {
  Log::trace(LOG_TAG, "BatchTotalLatencyHandler::operator()");

  auto &app_broker = AppBroker::get_instance();
  const auto &batch_meta = batch_buffer.read_meta();
  const auto batch_analyzing_start_timestamp = batch_meta.get_creation_timestamp();
  const auto batch_analyzing_end_timestamp = datetime::high_resolution_now();

  if (!batch_analyzing_start_timestamp.has_value()) {
    Log::error(LOG_TAG, "BatchTotalLatencyHandler - lack of batch start timestamp");
    return;
  }

  const auto latency = batch_analyzing_end_timestamp - *batch_analyzing_start_timestamp;
  app_broker.publish(AnalyticStepTime{std::string{OBSERVABILITY_TAG}, "Total", latency});
  app_broker.publish(AnalyticBatchSize{std::string{OBSERVABILITY_TAG}, batch_buffer.get_batch_size()});
}
}