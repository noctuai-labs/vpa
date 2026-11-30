#pragma once
#include <nct_core/ml/tasks/appearance_anomaly.hpp>
#include <nct_core/frames/transformers/resizer.hpp>
#include <nct_core/frames/frames_gpu_buffer.hpp>
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::appearanceanomaly {

class ScorePredictor : public AAppearanceAnomalyModelRunner {
 public:
  explicit ScorePredictor(std::unique_ptr<IModelInstance> &&model_instance, const Resolution &input_resolution,
                          int max_batch_size);
  [[nodiscard]] std::vector<AppearanceAnomalyScore> classify(const frames::IBatchedFrames &batched_frames) override;

 private:
  std::unique_ptr<frames::IBatchedFrames> transformed_frames;
  std::unique_ptr<frames::IResizer> resizer;
  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer;
  std::unique_ptr<Tensor4D<float>> input;
  std::unique_ptr<Tensor1D<float>> scores;
  std::unique_ptr<IModelIOBuffers> model_io_buffers;
  int max_batch_size_;

  void sync_input_to_gpu(int batch_size);
  void sync_output_to_cpu();
};

}