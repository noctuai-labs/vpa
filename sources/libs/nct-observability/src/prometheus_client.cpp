#include <nct_core/exceptions.hpp>
#include <nct_core/log.hpp>
#include <nct_core/utils/env.hpp>
#include <fmt/format.h>
#include "nct_observability/prometheus_client.hpp"
#include "prometheus/info.h"

namespace nct::observability {

namespace {
constexpr std::string_view LOG_TAG = "PrometheusClient";
constexpr std::string_view VPA_PROMETHEUS_PORT_NAME{"VPA_PROMETHEUS_PORT"};
constexpr std::string_view VPA_PROMETHEUS_INFO_NAME{"VPA_prometheus_metrics"};
constexpr std::string_view VPA_PROMETHEUS_INFO_HELP{
    "VPA Prometheus exposer server with metrics for observability purposes"};
constexpr std::string_view ANALYTIC_LABEL_KEY{"analytic"};
constexpr std::string_view STEP_LABEL_KEY{"step"};

std::string create_exposer_address() {
  const std::string ip{"0.0.0.0"};
  const std::string default_port{"9876"};
  const std::string desired_port{EnvProvider::get(VPA_PROMETHEUS_PORT_NAME, default_port)};
  return (ip + ":" + desired_port);
}
}

PrometheusClient& PrometheusClient::get_instance() {
  static PrometheusClient prometheus_client;
  return prometheus_client;
}

PrometheusClient::PrometheusClient()
    : exposer_{std::make_unique<prometheus::Exposer>(create_exposer_address())},
      registry_{std::make_shared<prometheus::Registry>()},
      analytic_step_time_{build_historgram_metric(
          "analytic_step_time", "Metric with a duration of a specific step of specific analytic processing")},
      analytic_batch_size_{
          build_historgram_metric("analytic_batch_size", "Metric with a batch size processed by a specific analytic")},
      analytic_num_objects_of_interests_{
          build_historgram_metric("analytic_num_objects_of_interests",
                                  "Metric with a total number of objects of interests for specific analytic.")} {
  prometheus::BuildInfo()
      .Name(std::string(VPA_PROMETHEUS_INFO_NAME))
      .Help(std::string(VPA_PROMETHEUS_INFO_HELP))
      .Register(*registry_);

  exposer_->RegisterCollectable(registry_);
  Log::debug(LOG_TAG, fmt::format("Prometheus Exposer server created at address: ", create_exposer_address()));
}

void PrometheusClient::operator()(const communication::ObservabilityMessage& message) {
  if (std::holds_alternative<communication::AnalyticStepTime>(message)) {
    analytic_step_time_
        .Add({{std::string(ANALYTIC_LABEL_KEY), std::get<communication::AnalyticStepTime>(message).analytic_tag},
              {std::string(STEP_LABEL_KEY), std::get<communication::AnalyticStepTime>(message).step_tag}},
             prometheus::Histogram::BucketBoundaries{})
        .Observe(std::get<communication::AnalyticStepTime>(message).latency.count());
  } else if (std::holds_alternative<communication::AnalyticBatchSize>(message)) {
    analytic_batch_size_
        .Add({{std::string(ANALYTIC_LABEL_KEY), std::get<communication::AnalyticBatchSize>(message).analytic_tag}},
             prometheus::Histogram::BucketBoundaries{})
        .Observe(std::get<communication::AnalyticBatchSize>(message).batch_size);
  } else if (std::holds_alternative<communication::AnalyticNumObjectsOfInterests>(message)) {
    analytic_num_objects_of_interests_
        .Add({{std::string(ANALYTIC_LABEL_KEY),
               std::get<communication::AnalyticNumObjectsOfInterests>(message).analytic_tag}},
             prometheus::Histogram::BucketBoundaries{})
        .Observe(std::get<communication::AnalyticNumObjectsOfInterests>(message).num_objects);
  } else {
    throw nct::InvalidArgument("Prometheus PerformanceMessage with unhandled type");
  }
}

prometheus::Family<prometheus::Histogram>& PrometheusClient::build_historgram_metric(const std::string& name,
                                                                                     const std::string& help) {
  return prometheus::BuildHistogram().Name(name).Help(help).Register(*registry_);
}
}