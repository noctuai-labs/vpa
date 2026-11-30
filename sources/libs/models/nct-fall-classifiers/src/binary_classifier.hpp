#pragma once

#include <nct_core/ml/tasks/fall_detection.hpp>
#include <nct_core/ml/tensor.hpp>
#include <nct_core/ml/chunked_batch_runner.hpp>
#include <nct_core/frames/transformers/resizer.hpp>
#include <nct_core/frames/frames_gpu_buffer.hpp>

#include <boost/none.hpp>

namespace nct::ml::fall {

class BinaryClassifier : public AFallClassifier {
  typedef ChunkedBatchRunner<FallScore, boost::none_t> ChunkedBatchRunner_t;

 public:
  explicit BinaryClassifier(std::unique_ptr<IModelInstance> &&model_instance, const Resolution &input_resolution,
                            const int max_batch_size);
  [[nodiscard]] std::vector<FallScore> classify(const frames::IBatchedFrames &batched_frames) override;
  std::optional<perf::Report> get_last_performance_report() const override { return performance_report_; }

 private:
  int max_batch_size_;
  Tensor4D<float> input;
  Tensor1D<float> scores;
  std::unique_ptr<IModelIOBuffers> model_io_buffers_;
  std::unique_ptr<frames::IBatchedFrames> transformed_frames;
  std::unique_ptr<frames::IResizer> resizer;
  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer;
  std::optional<perf::Report> performance_report_;
  std::unique_ptr<ChunkedBatchRunner_t> chunked_batch_runner_;

  void sync_input_to_gpu(int batch_size);
  void sync_output_to_cpu();
};

}