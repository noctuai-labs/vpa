#pragma once
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/frames/frames_gpu_buffer.hpp>
#include <nct_core/ml/tasks/detector.hpp>
#include <nct_core/ml/model_instance.hpp>
#include <nct_core/ml/tensor.hpp>
#include <nct_core/frames/transformers/resizer.hpp>
#include <nct_detectors/postprocessing/postprocessors.hpp>

namespace nct::ml::detector {

struct IOTensorNames {
  std::string input;
  std::string boxes;
  std::string classes;
  std::string scores;
};

class YoloBasedModelRunner : public ADetectorModelRunner {
 public:
  explicit YoloBasedModelRunner(std::unique_ptr<IModelInstance> &&model_instance,
                                std::unique_ptr<LabelMapper> &&label_mapper, const IOTensorNames &tensor_names,
                                std::unique_ptr<frames::IResizer> resizer,
                                std::unique_ptr<RGBFramesBuffer> input_gpu_buffer,
                                bool scale_boxes_to_detector_resolution);

  std::vector<DetectedObjects> detect_objects(frames::IBatchedFrames &batched_frames,
                                              const std::vector<DetectorSettingsValues> &settings) override;
  std::optional<perf::Report> get_last_performance_report() const override { return performance_report_; }

 private:
  Tensor4D<float> input_;
  Tensor3D<float> boxes_;
  Tensor2D<int> classes_;
  Tensor2D<float> scores_;
  std::shared_ptr<frames::IBatchedFrames> transformed_frames_;
  std::unique_ptr<frames::IResizer> resizer_;
  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer_;
  std::unique_ptr<IModelIOBuffers> model_io_buffers_;
  std::unique_ptr<SeparateTensorsDetectorPostprocessor> postprocessor_;
  std::optional<perf::Report> performance_report_;
  int max_batch_size_;
  Resolution input_resolution_;

  std::string_view perf_tag_;

  void sync_input_to_gpu(int batch_size);
  void sync_output_to_cpu();
};

}
