#pragma once
#include "nct_pose_estimators/trt_pose/postprocessor.hpp"
#include "model_config.hpp"

#include <nct_core/ml/tasks/pose_estimation.hpp>
#include <nct_core/ml/tensor.hpp>
#include <nct_core/frames/transformers/resizer.hpp>
#include <nct_core/frames/frames_gpu_buffer.hpp>

namespace nct::ml::pose {

class TRTPoseEstimationModelRunner : public APoseEstimationModelRunner {
 public:
  explicit TRTPoseEstimationModelRunner(std::unique_ptr<IModelInstance> &&model_instance,
                                        int max_batch_size,
                                        const TRTPoseModelConfig &model_config,
                                        const TRTPosePostprocessingConfig &postprocessing_config
  );

  [[nodiscard]] std::vector<Skeletons> estimate(const frames::IBatchedFrames &batched_frames) override;

 private:
  int max_batch_size_;
  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer_;
  Tensor4D<float> input_;
  Tensor4D<float> paf_;
  Tensor4D<float> cmap_;
  std::unique_ptr<frames::IBatchedFrames> transformed_frames_;
  std::unique_ptr<frames::IResizer> resizer_;
  std::unique_ptr<IModelIOBuffers> model_io_buffers_;
  TRTPosePostprocessor postprocessor_;

};
}