#pragma once

#include <nct_core/batch.hpp>
#include <nct_core/camera_info.hpp>
#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/plugin/workload.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_settings/analytics/intruderdetection.hpp>

#include <string>
#include <memory>

namespace nct::ml {

struct StaticIntruderDetectionSettings {
  bool use_history{false};
  int max_detections{15};
  float iou_threshold{0.4f};
  std::unordered_set<ObjectLabel> classes_to_detect{ObjectLabel::PERSON};
};

class IntruderdetectionWorkload : public AWorkload {
 public:
  explicit IntruderdetectionWorkload(const std::string &name, CUDAParameters &cuda_params,
                                     const StaticIntruderDetectionSettings &internal_settings);

  void set_analytic_settings(const settings::IntruderDetectionModule &new_settings);

 private:
  void initialize() override;
  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
  void fill_batch_detections_meta(const std::vector<DetectedObjects> &batched_detections,
                                  const frames::IBatchedFrames &frames, meta::BatchMeta &batch_meta) const;
  void fill_frame_detections_meta(const DetectedObjects &detected_objects, const UUID &stream_id,
                                  meta::BatchMeta &batch_meta) const;
  std::vector<DetectorSettingsValues> get_settings_for_inference(const frames::IBatchedFrames &frames) const;

  CUDAParameters &cuda_params_;
  settings::IntruderDetectionModule analytic_settings_;
  StaticIntruderDetectionSettings static_settings_;
  const std::string detector_variant_;
  std::unique_ptr<ADetectorModelRunner> detector_model_runner_;
};

}