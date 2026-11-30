#pragma once

#include <nct_core/plugin/workload.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include "sequences_cache.hpp"
#include "smoothing.hpp"

#include <nct_settings/analytics/action_classification.hpp>
#include <nct_core/ml/tasks/action_recognition.hpp>

namespace nct::ml {

class ActionClassificationWorkload : public AWorkload {
 public:
  explicit ActionClassificationWorkload(const std::string &name, CUDAParameters &cuda_params);

  void set_analytic_settings(const settings::ActionClassificationModule &new_settings) {
    analytic_settings_ = new_settings;
  }

 private:
  std::optional<ml::meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
  void initialize() override;

  CUDAParameters &cuda_params_;
  std::unique_ptr<AActionClassifierModelRunner> model_runner;
  settings::ActionClassificationModule analytic_settings_;
  SequenceCache sequence_cache;
  ActionScoreFilterBlock filter_block;
};

}