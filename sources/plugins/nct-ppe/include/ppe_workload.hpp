#pragma once

#include <chrono>
#include <type_traits>

#include <nct_core/plugin/workload.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/ml/tasks/ppe.hpp>
#include <nct_core/time.hpp>

#include <nct_settings/analytics/ppe.hpp>

#include <nct_plugin_common/inset_extractor.hpp>
#include <nct_plugin_common/temporal_state.hpp>
#include <nct_plugin_common/observability/num_obj_of_interests_counter.hpp>

#include "ppe_results_interpreter.hpp"
#include "ppe_filter.hpp"
#include "tools/conditional_crop.hpp"

namespace nct::ml {

struct StaticPPESettings {
  datetime::Seconds filters_invalidation_timeout;
  ExpandParameters expand_params;
  ConditionalCropParameters conditional_crop_params;
};

class PPEWorkload : public AWorkload {
 public:
  explicit PPEWorkload(const std::string &name, CUDAParameters &cuda_parameters, StaticPPESettings internal_settings);

  void set_analytic_settings(const settings::PPEModule &new_settings);

 private:
  std::unique_ptr<APPEClassifier> hat_vest_classifier_model_runner;
  CUDAParameters &cuda_parameters;
  DetectionFilterFn filter_function_;
  std::unique_ptr<InsetExtractor> inset_extractor_;
  settings::PPEModule analytic_settings_;

  TemporalState<PPEFilter, PPEScore, PPEScore> filters_state;
  PPEResultInterpreter interpreter;
  observability::NumObjectsOfInterestsCounter num_objects_of_interests_counter_;

  void initialize() override;
  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
  PPEScore get_final_ppe_score(ObjectID object_id, const datetime::Timestamp &timestamp, const PPEScore raw_score);
};

}