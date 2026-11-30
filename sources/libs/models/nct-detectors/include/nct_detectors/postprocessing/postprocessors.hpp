#pragma once
#include <memory>

#include <nct_core/ml/tensor.hpp>
#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/frames/frames.hpp>
#include <nct_settings/analytics/detector.hpp>

#include "label_mapper.hpp"
#include "candidate_parser.hpp"

namespace nct::ml {

/**
 * A common interface for all postprocessors,
 * its role is to provide unified settings for detector postprocessing.
 *
 */
class IDetectorPostprocessor {
 public:
  virtual ~IDetectorPostprocessor() = default;
};

struct DetectorSeparateTensors {
  Tensor3D<float> &boxes;
  Tensor2D<int> &classes;
  Tensor2D<float> &scores;
};

/**
 * Implementation of this class should provide an NMS algorithm with filtering only usable detecitons
 * that is able to run on batch of results.
 *
 * Classes that implements this interface should expect the output from the model
 * represented as three separate tensors:
 * <float> BOXES [B x N x 4] -
 * <int> CLASSES [B x N x 1] -
 * <float> SCORES [B x N x 1]-
 * B - Batch Size
 */
class SeparateTensorsDetectorPostprocessor : public IDetectorPostprocessor {
 public:
  explicit SeparateTensorsDetectorPostprocessor(std::unique_ptr<LabelMapper> label_mapper,
                                                const Resolution &detector_input_res,
                                                bool scale_boxes_to_detector_resolution);

  [[nodiscard]] std::vector<DetectedObjects> run(const DetectorSeparateTensors &tensors,
                                                 const frames::IBatchedFrames &batched_frames,
                                                 const std::vector<DetectorSettingsValues> &settings);

  [[nodiscard]] DetectedObjects run(const Tensor2D<float> &boxes, const Tensor1D<int> &classes,
                                    const Tensor1D<float> &scores, const frames::AFrame &frame,
                                    const DetectorSettingsValues &settings) const;

 private:
  CandidateParserFromSeparateTensors candidate_parser;

  mutable std::map<StreamUUID, CandidatesByClassID> detection_history;
  static void check_tensors_batch(const DetectorSeparateTensors &tensors, int batch_size,
                                  const std::vector<DetectorSettingsValues> &settings);
};
}