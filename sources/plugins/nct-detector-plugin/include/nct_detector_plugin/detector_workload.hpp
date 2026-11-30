#pragma once
#include "static_settings.hpp"
#include <nct_core/plugin/workload.hpp>
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/batch.hpp>

#include <nct_settings/analytics/detector.hpp>
#include <nct_settings/analytics/model.hpp>

#include <map>

namespace nct::ml {

class DetectorWorkload : public AWorkload {
 public:
  explicit DetectorWorkload(const std::string &name, CUDAParameters &cuda_params,
                            const settings::DetectorStaticSettings &static_settings)
      : AWorkload(name), static_settings_(static_settings), cuda_params_(cuda_params) {}

  void set_analytic_settings(const settings::DetectorModule &new_settings);
  std::optional<perf::Report> get_last_performance_report() const override { return performance_report_; };

 private:
  settings::DetectorModule analytic_settings_;
  settings::DetectorStaticSettings static_settings_;
  std::optional<perf::Report> performance_report_;

  CUDAParameters &cuda_params_;
  std::unique_ptr<ADetectorModelRunner> detector_model_runner_;

  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
  void initialize() override;

  std::vector<DetectorSettingsValues> get_settings_for_inference(const frames::IBatchedFrames &frames) const;

  void fill_batch_detections_meta(const std::vector<DetectedObjects> &batched_detections,
                                  const frames::IBatchedFrames &frames, meta::BatchMeta &batch_meta);
  void fill_frame_detections_meta(const DetectedObjects &detected_objects, const UUID &stream_id,
                                  meta::FrameMeta &frame_meta);
};
}