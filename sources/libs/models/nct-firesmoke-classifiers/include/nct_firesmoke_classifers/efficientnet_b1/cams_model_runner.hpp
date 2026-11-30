#pragma once

#include <nct_core/ml/tasks/firesmoke.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/frames/frames_gpu_buffer.hpp>
#include "nct_firesmoke_classifers/efficientnet_b1/tools/cam_box_cutter.hpp"
#include <nct_core/ml/tensor.hpp>
#include <nct_tensorrt/dynamic_trt_engine.hpp>

#include <nct_core/frames/transformers/resizer.hpp>
#include <opencv2/core/mat.hpp>

namespace nct::ml::firesmoke {

struct FireSmokeCAMSModelOutput {
  float fire_score;
  float smoke_score;
  cv::Mat fire_cam;
  cv::Mat smoke_cam;
};

class CAMSModelRunner : public AFireSmokeCAMSClassifier {
 public:
  explicit CAMSModelRunner(std::unique_ptr<IModelInstance> &&model_instance);

  [[nodiscard]] std::vector<FiresmokeScore> classify(frames::IBatchedFrames &batched_frames) override;
  std::optional<perf::Report> get_last_performance_report() const override;

  static int infer_cam_size(int input_dimension);

 private:
  Tensor4D<float> input;
  Tensor1D<float> fire_scores;
  Tensor1D<float> smoke_scores;
  Tensor3D<float> fire_cams;
  Tensor3D<float> smoke_cams;
  Resolution input_resolution_;

  std::unique_ptr<IModelIOBuffers> model_io_buffers_;
  std::unique_ptr<frames::IBatchedFrames> transformed_frames;
  std::unique_ptr<frames::IResizer> resizer;
  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer;
  Resolution cam_size_;
  std::optional<perf::Report> performance_report_;

  int max_batch_size_;

  std::vector<FireSmokeCAMSModelOutput> parse_output_from_tensors(int batch_size);
  void sync_input_to_gpu(int batch_size);
  void sync_output_to_cpu();
};

class CamsV2ModelRunner : public AFireSmokeCAMSClassifier {
 public:
  explicit CamsV2ModelRunner(
      std::unique_ptr<IModelInstance> &&model_instance
  );

 private:
  int max_batch_size_;
  Resolution input_resolution_;
  Tensor4D<float> input_;
  Tensor2D<float> scores_;
  Tensor4D<float> cams_;

  std::unique_ptr<IModelIOBuffers> model_io_buffers_;
  std::unique_ptr<frames::IBatchedFrames> transformed_frames;
  std::unique_ptr<frames::IResizer> resizer;
  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer;

  void sync_input_to_gpu(int batch_size);
  void sync_output_to_cpu();
  [[nodiscard]] std::vector<FiresmokeScore> classify(frames::IBatchedFrames &batched_frames) override;
};

}