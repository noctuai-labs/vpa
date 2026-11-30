#pragma once

#include <nct_core/plugin/workload.hpp>
#include <nct_core/utils/gpu_parameters.hpp>

#include <nct_settings/analytics/model.hpp>
#include <nct_settings/analytics/pose_estimation.hpp>
#include <nct_plugin_common/inset_extractor.hpp>
#include <nct_core/ml/tasks/pose_estimation.hpp>
#include <nct_core/frames/transformers/mosaicer.hpp>

namespace nct {

class PoseEstimationWorkload : public AWorkload {

 public:
  explicit PoseEstimationWorkload(const std::string &name, CUDAParameters &cuda_parameters);

  void set_analytic_settings(const settings::PoseEstimationModule &new_settings) {
    analytic_settings_ = new_settings;
  };

 private:
  settings::PoseEstimationModule analytic_settings_;
  std::unique_ptr<InsetExtractor> inset_extractor_;
  std::unique_ptr<ml::pose::APoseEstimationModelRunner> model_runner_;
  std::unique_ptr<frames::IMosaicer> mosaicer_;

  void initialize() override;
  std::optional<ml::meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
};

}