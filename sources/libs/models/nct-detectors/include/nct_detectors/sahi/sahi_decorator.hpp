#pragma once
#include <nct_detectors/sahi/sahi_calculator.hpp>
#include <nct_detectors/postprocessing/nms_runner.hpp>
#include <nct_core/ml/tasks/detector/model_runner.hpp>
#include <nct_core/utils/env.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/extractor.hpp>
#include <fmt/format.h>

#include <algorithm>
#include <memory>
#include <type_traits>
#include <utility>

namespace nct::ml::detector {

class SAHIDetectionError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

template <typename ModelRunnerT>
class SAHIDecorator : public ModelRunnerT {
  static_assert(std::is_base_of_v<ADetectorModelRunner, ModelRunnerT>,
                "SAHIDecorator base template class should be derived of ADetectorModelRunner");

 public:
  template <typename... Args>
  SAHIDecorator(const bool toggle, Args &&...args) : ModelRunnerT(std::forward<Args>(args)...), toggle_{toggle} {
    const std::string sahi_resolution{EnvProvider::get(VPA_SAHI_RESOLUTION_NAME, std::string(default_sahi_resolution))};
    const float sahi_x_overlap{EnvProvider::get(VPA_SAHI_OVERLAP_X_NAME, default_sahi_overlap)};
    const float sahi_y_overlap{EnvProvider::get(VPA_SAHI_OVERLAP_Y_NAME, default_sahi_overlap)};

    sahi_calculator_ = std::make_unique<SAHICalculator>(sahi_resolution, sahi_x_overlap, sahi_y_overlap);
  }

  std::vector<DetectedObjects> detect_objects(frames::IBatchedFrames &batched_frames,
                                              const std::vector<DetectorSettingsValues> &settings) override {
    if (toggle_) {
      Log::debug(LOG_TAG, "SAHI detection has started");

      SAHIGrids grids;
      grids.reserve(batched_frames.get_frame_count());

      for (int idx = 0; idx < batched_frames.get_frame_count(); ++idx) {
        grids.push_back(sahi_calculator_->get_grid(batched_frames[idx].get_resolution()));
      }

      Log::debug(LOG_TAG, fmt::format("{} SAHI grids created", batched_frames.get_frame_count()));

      const InferenceRunParameters inference_runs_parameters =
          SAHICalculator::calculate_inference_run_parameters(grids, ModelRunnerT::get_model_max_batch_size());

      Log::debug(LOG_TAG, fmt::format("Inference runs parameters calculated witch max. batch size {}",
                                      ModelRunnerT::get_model_max_batch_size()));

      std::vector<DetectedObjects> all_insets_detections;
      all_insets_detections.reserve(SAHICalculator::get_total_insets_number(grids));

      int current_frame_index{0};

      for (int chunk_idx = 0; chunk_idx < inference_runs_parameters.size(); ++chunk_idx) {
        const int next_run_first_index = inference_runs_parameters.get_index(chunk_idx);
        const int current_run_batch_size = inference_runs_parameters.get_batch_size(chunk_idx);
        frames::opencv::BatchedFrames inference_frames{current_run_batch_size};
        std::vector<DetectorSettingsValues> inference_settings;
        inference_settings.reserve(current_run_batch_size);

        Log::debug(LOG_TAG, fmt::format("Inference run {}/{} with {} number of insets", (chunk_idx + 1),
                                        inference_runs_parameters.size(), current_run_batch_size));

        while (current_frame_index < next_run_first_index) {
          const auto sahi_insets =
              extractor_.extract_regions(batched_frames[current_frame_index], grids[current_frame_index].insets);
          for (int inset_idx = 0; inset_idx < sahi_insets->get_frame_count(); ++inset_idx) {
            inference_frames.add_frame((*sahi_insets)[inset_idx]);
            DetectorSettingsValues inset_settings = settings[current_frame_index];
            // max. number of detections for entire frame (the first frame in each sahi insets set) should be big enough
            if (0 == inset_idx) {
              inset_settings.max_detections = sahi_entire_frame_max_detections;
            }
            inference_settings.push_back(inset_settings);
          }
          Log::debug(LOG_TAG, fmt::format("{} SAHI insets extracted from frame nr {}", sahi_insets->get_frame_count(),
                                          current_frame_index));
          current_frame_index++;
        }

        Log::debug(LOG_TAG, "Start real detection");
        std::vector<DetectedObjects> chunk_detected_objects =
            ModelRunnerT::detect_objects(inference_frames, inference_settings);
        all_insets_detections.insert(all_insets_detections.end(), chunk_detected_objects.begin(),
                                     chunk_detected_objects.end());
      }

      std::vector<DetectedObjects> frames_detections =
          convert_to_frames_detections(all_insets_detections, batched_frames, grids);

      Log::debug(LOG_TAG, fmt::format("Converted {} insets detections sets to {} frames detections",
                                      all_insets_detections.size(), frames_detections.size()));

      if (frames_detections.size() != settings.size()) {
        const std::string message{
            fmt::format("Something went wrong. Number of generated frame detections sets ({}) is different than number "
                        "of settings ({})",
                        frames_detections.size(), settings.size())};
        Log::error(LOG_TAG, message);
        throw SAHIDetectionError(message);
      }

      if (check_if_only_one_class(settings)) {
        Log::debug(LOG_TAG, "Detections run with only 1 class in settings. Run NMS without class splitting");
        int frame_idx{0};
        for (DetectedObjects &detections_on_frame : frames_detections) {
          NMSRunner::run(detections_on_frame, settings[frame_idx].iou_threshold, sahi_entire_frame_max_detections);
          frame_idx++;
        }
        return frames_detections;
      }
      // if we have more than 1 class in detections we have to run NMS on each class detections separately
      Log::debug(LOG_TAG,
                 "Detections run with more than 1 class in settings. Have to split detections by classes before NMS");
      FrameDetectionsByClass frames_class_detections{split_detections_by_class(frames_detections)};

      int frame_idx{0};
      for (DetectionsByClass &detections_by_class : frames_class_detections) {
        for (auto &[class_label, class_detections] : detections_by_class) {
          Log::debug(LOG_TAG, fmt::format("Run NMS on frame nr {} for {} detections of class {}", frame_idx,
                                          class_detections.size(), class_label));
          NMSRunner::run(class_detections, settings[frame_idx].iou_threshold, sahi_entire_frame_max_detections);
        }
        frame_idx++;
      }

      Log::debug(LOG_TAG, "SAHI detection has finished");

      return merge_detections(frames_class_detections);
    } else {
      Log::debug(LOG_TAG, "SAHI decoration disabled, run normal detection");
      return ModelRunnerT::detect_objects(batched_frames, settings);
    }
  }

 private:
  using DetectionsByClass = std::map<ObjectLabel, DetectedObjects>;
  using FrameDetectionsByClass = std::vector<DetectionsByClass>;

  std::vector<DetectedObjects> convert_to_frames_detections(const std::vector<DetectedObjects> &insets_detections,
                                                            const frames::IBatchedFrames &origin_frames,
                                                            const SAHIGrids &grids) const {
    std::vector<DetectedObjects> frames_detections(grids.size());
    int inset_detections_idx{0};

    for (int grid_idx = 0; grid_idx < grids.size(); ++grid_idx) {
      for (int inset_idx = 0; inset_idx < grids.at(grid_idx).size(); ++inset_idx) {
        const DetectedObjects &one_inset_detections = insets_detections.at(inset_detections_idx);
        const AbsoluteBox &inset_bbox = grids.at(grid_idx).insets.at(inset_idx);
        for (int detection_idx = 0; detection_idx < one_inset_detections.size(); ++detection_idx) {
          const DetectedObject &detection = one_inset_detections.at(detection_idx);
          frames_detections.at(grid_idx).push_back(
              convert_to_frame_coordinates(detection, inset_bbox, origin_frames[grid_idx].get_resolution()));
        }
        inset_detections_idx++;
      }
    }

    return frames_detections;
  }

  DetectedObject convert_to_frame_coordinates(const DetectedObject &detection_on_inset, const AbsoluteBox &inset_bbox,
                                              const Resolution frame_resolution) const {
    const AbsoluteBox &bbox_on_inset = detection_on_inset.absolute_box;
    DetectedObject detection_on_entire_frame{detection_on_inset};
    detection_on_entire_frame.absolute_box =
        AbsoluteBox(Point<int>(inset_bbox.x1 + bbox_on_inset.x1, inset_bbox.y1 + bbox_on_inset.y1), bbox_on_inset.width,
                    bbox_on_inset.height);
    detection_on_entire_frame.relative_box = detection_on_entire_frame.absolute_box / frame_resolution;

    return detection_on_entire_frame;
  }

  FrameDetectionsByClass split_detections_by_class(const std::vector<DetectedObjects> &frames_all_detections) const {
    FrameDetectionsByClass frames_splitted_detections{};
    frames_splitted_detections.reserve(frames_all_detections.size());

    int idx = 0;
    for (const auto &frame_detections : frames_all_detections) {
      DetectionsByClass classes_detections{};
      for (const auto &detection : frame_detections) {
        classes_detections[detection.label].push_back(detection);
      }

      Log::debug(LOG_TAG, fmt::format("{} detections were splitted for frame nr {}", frame_detections.size(), idx));
      for (auto &[label, detections_count] : classes_detections) {
        Log::debug(LOG_TAG, fmt::format("Class {} -> detections: {}", label, detections_count.size()));
      }
      frames_splitted_detections.push_back(std::move(classes_detections));
      idx++;
    }

    return frames_splitted_detections;
  }

  std::vector<DetectedObjects> merge_detections(const FrameDetectionsByClass &splitted_detections) const {
    std::vector<DetectedObjects> frames_all_detections(splitted_detections.size());

    int frame_idx{0};
    for (const DetectionsByClass &detections_by_class : splitted_detections) {
      for (const auto &[class_label, class_detections] : detections_by_class) {
        for (const auto detection : class_detections) {
          frames_all_detections.at(frame_idx).push_back(detection);
        }
      }
      frame_idx++;
    }

    return frames_all_detections;
  }

  bool check_if_only_one_class(const std::vector<DetectorSettingsValues> &settings) {
    std::unordered_set<ObjectLabel> all_classes{};

    for (const auto &frame_settings : settings) {
      if (frame_settings.classes.size() != 1) {
        return false;
      }
      all_classes.insert(*(frame_settings.classes.begin()));
    }

    return all_classes.size() == 1;
  }

  // TODO: SAHI configuration using static variables is ok now but if we want many SAHIDecorators with different
  // configurations it should be refactored
  static constexpr std::string_view LOG_TAG = "SAHI";
  static constexpr std::string_view VPA_SAHI_RESOLUTION_NAME{"VPA_SAHI_RESOLUTION"};
  static constexpr std::string_view VPA_SAHI_OVERLAP_X_NAME{"VPA_SAHI_OVERLAP_X"};
  static constexpr std::string_view VPA_SAHI_OVERLAP_Y_NAME{"VPA_SAHI_OVERLAP_Y"};
  static constexpr std::string_view default_sahi_resolution{"320x320"};
  static constexpr float default_sahi_overlap{0.2};
  static constexpr int sahi_entire_frame_max_detections{60};

  const bool toggle_;
  frames::opencv::Extractor extractor_{};
  std::unique_ptr<SAHICalculator> sahi_calculator_{nullptr};
};
}