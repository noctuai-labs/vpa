#include <nct_core/ml/tasks/firesmoke.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include "nct_core/frames/frames_gpu_buffer.hpp"
#include <nct_core/ml/tensor.hpp>

#include <nct_core/frames/transformers/resizer.hpp>

namespace nct::ml::firesmoke::efficientnetB1 {

class EfficientNetB1ModelRunner : public AFiresmokeClassifier {
 public:
  explicit EfficientNetB1ModelRunner(std::unique_ptr<IModelInstance> &&model_instance,
                                     const Resolution &input_resolution, const int max_batch_size);

  void classify(const frames::IBatchedFrames &batched_frames,
                std::vector<ml::FiresmokeScore> &result_scores_out) override;
  std::optional<perf::Report> get_last_performance_report() const override;

 private:
  Tensor4D<float> input;
  Tensor1D<float> fire_scores;
  Tensor1D<float> smoke_scores;
  std::unique_ptr<IModelIOBuffers> model_io_buffers_;
  std::unique_ptr<frames::IBatchedFrames> transformed_frames;
  std::unique_ptr<frames::IResizer> resizer;
  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer;
  std::optional<perf::Report> performance_report_;
  int max_batch_size_;

  void parse_scores_from_tensors(int batch_size, std::vector<ml::FiresmokeScore> &result_scores_out);
  void sync_input_to_gpu(int batch_size);
  void sync_output_to_cpu();
};

class EfficientnetPytorchModelRunner : public AFiresmokeClassifier {
 public:
  explicit EfficientnetPytorchModelRunner(std::unique_ptr<IModelInstance> &&model_instance);

  void classify(const frames::IBatchedFrames &batched_frames,
                std::vector<ml::FiresmokeScore> &result_scores_out) override;

 private:
  Tensor4D<float> input;
  Tensor2D<float> output;
  std::unique_ptr<IModelIOBuffers> model_io_buffers_;
  std::unique_ptr<frames::IBatchedFrames> transformed_frames;
  std::unique_ptr<frames::IResizer> resizer;
  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer;
  int max_batch_size_;

  void parse_scores_from_tensors(int batch_size, std::vector<ml::FiresmokeScore> &result_scores_out);
  void sync_input_to_gpu(int batch_size);
  void sync_output_to_cpu();
};
}
