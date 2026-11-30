#pragma once

#include <nct_core/plugin/workload.hpp>
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/ml/tasks/firesmoke.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/camera_info.hpp>
#include <nct_core/ml/smoothing/score_filter.hpp>
#include <nct_core/batch.hpp>
#include <nct_core/ml/tasks/wildfire.hpp>
#include <nct_core/frames/transformers/extractor.hpp>
#include <nct_firesmoke_classifers/utils/firesmoke_filter.hpp>
#include <nct_firesmoke_classifers/utils/firesmoke_interpreter.hpp>
#include <nct_firesmoke_classifers/variants.hpp>
#include <nct_core/frames/frames.hpp>

#include <nct_settings/analytics/firesmoke.hpp>

namespace nct::ml {

struct StaticWildfireSettings {
  MaxChangeRateFilterSettings smoke_filter_settings;
  Resolution grid_resolution;
  float first_step_threshold;
};

using GridFilters = std::map<GridIdx, MaxChangeRateFilter>;

class WildfireWorkload : public AWorkload {
 public:
  explicit WildfireWorkload(const std::string &name, CUDAParameters &cuda_params,
                            const StaticWildfireSettings &internal_settings);

  void on_stream_added(StreamID stream_id) override;
  void set_analytic_settings(const settings::FireSmokeModule &new_settings);

 private:
  CUDAParameters &cuda_params;

  settings::FireSmokeModule analytic_settings_;

  std::unique_ptr<AFiresmokeClassifier> firesmoke_classifier_model_runner;
  std::map<StreamUUID, GridFilters> filters;
  FiresmokeInterpreter interpreter;
  std::unique_ptr<frames::IExtractor> extractor_;
  StaticWildfireSettings settings_;

  std::optional<perf::Report> performance_report = std::nullopt;
  void initialize() override;
  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;

  WildfireGridResult run_second_inference_step_if_needed(const WildfireGridResult &grid_result,
                                                         const frames::AFrame &frame) const;
};
}