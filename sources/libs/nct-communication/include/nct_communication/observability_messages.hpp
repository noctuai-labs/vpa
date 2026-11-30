#pragma once
#include <nct_core/time.hpp>
#include <nct_core/performance/report.hpp>

#include <variant>
#include <string>
#include <ostream>

namespace nct::communication {

struct AnalyticStepTime {
  std::string analytic_tag;
  std::string step_tag;
  datetime::Microseconds latency;

  static void publish_all(const std::string &analytic_tag, const perf::Timings &steps_time);
};

struct AnalyticBatchSize {
  std::string analytic_tag;
  std::size_t batch_size;
};

struct AnalyticNumObjectsOfInterests {
  std::string analytic_tag;
  uint32_t num_objects;
};

using ObservabilityMessage = std::variant<AnalyticStepTime, AnalyticBatchSize, AnalyticNumObjectsOfInterests>;

std::ostream &operator<<(std::ostream &os, const ObservabilityMessage &message);
std::ostream &operator<<(std::ostream &os, const AnalyticStepTime &step_time_message);
std::ostream &operator<<(std::ostream &os, const AnalyticBatchSize &batch_size_message);
std::ostream &operator<<(std::ostream &os, const AnalyticNumObjectsOfInterests &num_objects_of_interests);

}