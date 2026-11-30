#include "nct_communication/observability_messages.hpp"
#include "nct_communication/broker.hpp"

namespace nct::communication {

void AnalyticStepTime::publish_all(const std::string &analytic_tag, const perf::Timings &steps_time) {
  for (const auto &[step_tag, latency] : steps_time) {
    publish_observability_message<AnalyticStepTime>(analytic_tag, step_tag, latency);
  }
}

std::ostream &operator<<(std::ostream &os, const ObservabilityMessage &message) {
  if (std::holds_alternative<AnalyticStepTime>(message)) {
    os << std::get<AnalyticStepTime>(message);
  } else if (std::holds_alternative<AnalyticBatchSize>(message)) {
    os << std::get<AnalyticBatchSize>(message);
  } else if (std::holds_alternative<AnalyticNumObjectsOfInterests>(message)) {
    os << std::get<AnalyticNumObjectsOfInterests>(message);
  } else {
    os << "nct::communication::ObservabilityMessage unhandled variant type";
  }
  return os;
}

std::ostream &operator<<(std::ostream &os, const AnalyticStepTime &step_time_message) {
  os << "Type: AnalyticStepTime"
     << ", analytic_tag: " << step_time_message.analytic_tag << ", step_tag: " << step_time_message.step_tag
     << ", latency [ms]: " << step_time_message.latency.count() / 1000.0;
  return os;
}

std::ostream &operator<<(std::ostream &os, const AnalyticBatchSize &batch_size_message) {
  os << "Type: AnalyticBatchSize"
     << ", analytic_tag: " << batch_size_message.analytic_tag << ", batch_size: " << batch_size_message.batch_size;
  return os;
}

std::ostream &operator<<(std::ostream &os, const AnalyticNumObjectsOfInterests &detections_count_message) {
  os << "Type: AnalyticNumObjectsOfInterests"
     << ", analytic_tag: " << detections_count_message.analytic_tag
     << ", num_objects: " << detections_count_message.num_objects;
  return os;
}

}