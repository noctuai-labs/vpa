#pragma once

#include "nct_core/plugin/workload.hpp"
#include "nct_core/geometry/primitives.hpp"
#include "nct_core/utils/gpu_parameters.hpp"
#include "nct_core/camera_info.hpp"

#include "nct_core/batch.hpp"

#include "nct_settings/analytics/model.hpp"
#include "nct_settings/analytics/bed_exit.hpp"

namespace nct::ml {

class BedExitWorkload : public AWorkload {
 public:
  explicit BedExitWorkload(const std::string &name, const CUDAParameters &cuda_params);

  void set_analytic_settings(const settings::BedExitModule &new_settings);
  std::optional<perf::Report> get_last_performance_report() const override { return performance_report_; }

 private:
  settings::BedExitModule analytic_settings;
  nct::CUDAParameters cuda_parameters_;

  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
  std::optional<perf::Report> performance_report_;

  void initialize() override;
};
}