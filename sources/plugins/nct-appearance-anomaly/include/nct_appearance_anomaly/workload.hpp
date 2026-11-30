#pragma once

#include <chrono>
#include <type_traits>

#include <nct_core/plugin/workload.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/ml/tasks/ppe.hpp>
#include <nct_core/time.hpp>
#include <nct_core/ml/tasks/appearance_anomaly.hpp>

#include <nct_settings/analytics/model.hpp>
#include <nct_settings/analytics/appearance_anomaly.hpp>

#include <nct_plugin_common/inset_extractor.hpp>
#include "nct_appearance_anomaly/results_interpreter.hpp"
#include "nct_appearance_anomaly/smoothing.hpp"

namespace nct {

struct StaticAppearanceAnomalySettings {
  datetime::Seconds filters_invalidation_timeout;
  float anomaly_threshold;
};

class AppearanceAnomalyWorkload : public AWorkload {
 public:
  explicit AppearanceAnomalyWorkload(const std::string &name, CUDAParameters &cuda_parameters,
                                     StaticAppearanceAnomalySettings internal_settings);

  void set_analytic_settings(const settings::AppearanceAnomalyModule &new_settings);

 private:
  std::unique_ptr<ml::AAppearanceAnomalyModelRunner> classifier_model_runner;
  CUDAParameters &cuda_parameters;

  // inset extraction + box manipulations
  std::unique_ptr<InsetExtractor> extractor;

  // settings
  settings::AppearanceAnomalyModule analytic_settings;

  // tracking + smoothing
  TemporalState<ml::AppearanceAnomalyFilter, float, float> filters_state;

  // results parsing
  AppearanceAnomalyResultInterpreter interpreter;

  void initialize() override;
  std::optional<ml::meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
};

}