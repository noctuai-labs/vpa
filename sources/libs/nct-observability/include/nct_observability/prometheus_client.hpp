#pragma once
#include <memory>
#include <nct_communication/observability_messages.hpp>

#include "prometheus/exposer.h"
#include "prometheus/family.h"
#include "prometheus/histogram.h"
#include "prometheus/registry.h"

namespace nct::observability {

class PrometheusClient {
 public:
  ~PrometheusClient(){};
  PrometheusClient(const PrometheusClient&) = delete;
  PrometheusClient(PrometheusClient&&) = delete;
  PrometheusClient& operator=(const PrometheusClient&) = delete;
  PrometheusClient& operator=(PrometheusClient&&) = delete;

  static PrometheusClient& get_instance();

  void operator()(const communication::ObservabilityMessage& message);

 private:
  PrometheusClient();

  prometheus::Family<prometheus::Histogram>& build_historgram_metric(const std::string& name, const std::string& help);

  std::unique_ptr<prometheus::Exposer> exposer_;
  // std::shared_ptr for prometheus::Registry type is required by Prometheus lib API
  std::shared_ptr<prometheus::Registry> registry_;
  prometheus::Family<prometheus::Histogram>& analytic_step_time_;
  prometheus::Family<prometheus::Histogram>& analytic_batch_size_;
  prometheus::Family<prometheus::Histogram>& analytic_num_objects_of_interests_;
};
}