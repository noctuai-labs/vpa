#pragma once

#include <nct_core/plugin/workload.hpp>
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/ml/tasks/firesmoke.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/camera_info.hpp>
#include <nct_core/ml/smoothing/score_filter.hpp>
#include <nct_core/batch.hpp>
#include <nct_core/ml/tasks/firesmoke.hpp>
#include <nct_core/frames/transformers/extractor.hpp>
#include <nct_firesmoke_classifers/utils/firesmoke_filter.hpp>
#include <nct_firesmoke_classifers/utils/firesmoke_interpreter.hpp>
#include <nct_firesmoke_classifers/variants.hpp>

#include <nct_settings/analytics/firesmoke.hpp>

namespace nct::ml {

struct StaticWildfireSettings {
  bool is_second_step_enabled;
  MaxChangeRateFilterSettings fire_filter_settings;
  MaxChangeRateFilterSettings smoke_filter_settings;
  int min_close_look_size;
  firesmoke::Variant model_variant;
};

class TunnelFiresmokeWorkload : public AWorkload {
 public:
  explicit TunnelFiresmokeWorkload(const std::string &name, CUDAParameters &cuda_params,
                                   const StaticWildfireSettings &internal_settings);

  void on_stream_added(StreamID stream_id) override;
  void set_analytic_settings(const settings::FireSmokeModule &new_settings);
  std::optional<perf::Report> get_last_performance_report() const override;

 private:
  CUDAParameters &cuda_params;

  settings::FireSmokeModule analytic_settings_;

  std::unique_ptr<AFiresmokeClassifier> firesmoke_classifier_model_runner;
  std::unique_ptr<AFireSmokeCAMSClassifier> firesmoke_cams_model_runner;
  std::map<StreamUUID, FiresmokeFilter> filters;
  FiresmokeInterpreter interpreter;
  std::unique_ptr<frames::IExtractor> extractor_;
  StaticWildfireSettings settings_;

  std::optional<perf::Report> performance_report = std::nullopt;
  void initialize() override;
  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
  [[nodiscard]] perf::Report run_second_look(frames::IBatchedFrames &batched_frames,
                                             std::vector<FiresmokeScore> &first_look_outputs);
};
}