//
// Created by mkuprowski on 02.08.22.
//

#pragma once

#include "nct_core/plugin/workload.hpp"
#include "nct_core/ml/tasks/motion_anomaly.hpp"

#include <nct_settings/analytics/model.hpp>
#include <nct_settings/analytics/motion_anomaly.hpp>

struct StaticMotionAnomalySettings {
  float anomaly_threshold;
};

namespace nct {

class MotionAnomalyWorkload : public AWorkload {
 public:
  explicit MotionAnomalyWorkload(const std::string &name, const StaticMotionAnomalySettings &static_settings)
      : AWorkload(name),
        static_settings_(static_settings){

        };

  void set_analytic_settings(const settings::MotionAnomalyModule &new_settings) { analytic_settings_ = new_settings; }

  void initialize() override;
  std::optional<ml::meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;

 private:
  std::unique_ptr<ml::IMotionAnomalyModelRunner> motion_anomaly_model_runner_;
  settings::MotionAnomalyModule analytic_settings_;
  std::unique_ptr<frames::IBatchedFrames> previous_frames_;
  StaticMotionAnomalySettings static_settings_;
  bool is_first_frame_{true};
};

}