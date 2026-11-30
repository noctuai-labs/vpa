#include "performance_monitoring.hpp"
#include "logging.hpp"
#include "nct_administration/context.hpp"
#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct {

using namespace communication;

void report_performance_metrics_if_available(const ml::AWorkload &workload) {
#ifdef MEASURE_PERFORMANCE
  if (const auto &perf_report = workload.get_last_performance_report(); perf_report.has_value()) {
#ifdef REPORT_PERFORMANCE
    static auto &broker = AppBroker::get_instance();
    static const auto &context = adm::Context::get_instance();
    Log::debug("Perf", fmt::format("{}", *perf_report));
    broker.publish_performance(Performance(context.app_id_provider.get(), *perf_report));
#endif
  } else {
    Log::debug("PerfReport", fmt::format("Performance metrics for [plugin: {}] are not available", workload.name));
  }
#endif
}

}