#pragma once

#include <nct_core/batch.hpp>
#include <nct_core/camera_info.hpp>
#include <nct_core/frames/transformers/extractor.hpp>
#include <nct_core/geometry/inference_area_calculator.hpp>
#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/plugin/workload.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_settings/analytics/flareinspection.hpp>

#include <string>
#include <memory>

namespace nct::ml {

struct StaticFlareinspectionSettings {
  bool use_history{false};
  int max_detections{15};
  float iou_threshold{0.4f};
  float global_min_detection_threshold{0.3f};
  std::unordered_set<ObjectLabel> classes_to_detect{ObjectLabel::FLARE_FIRE, ObjectLabel::FLARE_SMOKE};
};

class FlareinspectionWorkload : public AWorkload {
 public:
  explicit FlareinspectionWorkload(const std::string &name, CUDAParameters &cuda_params,
                                   const StaticFlareinspectionSettings &internal_settings);

  void set_analytic_settings(const settings::FlareInspectionModule &new_settings);

 private:
  struct ROI_data {
    std::string id;
    AbsoluteBox bbox_on_original_frame;
    AbsoluteBox calculated_inference_area;
    Resolution origin_frame_resolution;

    ROI_data(std::string id, AbsoluteBox bbox_on_original_frame, AbsoluteBox calculated_inference_area,
             Resolution origin_frame_resolution)
        : id{id},
          bbox_on_original_frame{bbox_on_original_frame},
          calculated_inference_area{calculated_inference_area},
          origin_frame_resolution{origin_frame_resolution} {};
  };

  void initialize() override;
  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
  std::vector<DetectorSettingsValues> get_settings_for_inference(const frames::IBatchedFrames &frames) const;
  ROI_data get_entire_frame_roi_data(const frames::AFrame &frame) const;
  void fill_frame_meta(const DetectedObjects &detected_objects, meta::FrameMeta &frame_meta,
                       const ROI_data &roi_data) const;
  void fill_batch_meta(const std::vector<DetectedObjects> &batched_detections, const frames::IBatchedFrames &frames,
                       meta::BatchMeta &batch_meta, const std::vector<ROI_data> &rois_data) const;
  FlareDetectionResult fill_fire_or_smoke_meta(const DetectedObjects &detected_objects, const ObjectLabel label,
                                               const float real_threshold, const ROI_data &roi_data) const;
  void adjust_detection_bbox_to_monitoring_zone(AbsoluteBox &detection_bbox,
                                                const AbsoluteBox &monitoring_zone_bbox) const;

  CUDAParameters &cuda_params_;
  settings::FlareInspectionModule analytic_settings_;
  StaticFlareinspectionSettings static_settings_;
  const std::string detector_variant_;
  InferenceAreaCalculator inference_area_calc_;
  std::unique_ptr<ADetectorModelRunner> detector_model_runner_;
  std::unique_ptr<frames::IExtractor> extractor_;
};

}