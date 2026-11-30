#pragma once

#include <nct_core/ml/tasks/ppe.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/frames/transformers/resizer.hpp>
#include <nct_core/frames/frames_gpu_buffer.hpp>
#include <nct_core/ml/tensor.hpp>

#include <nct_core/ml/chunked_batch_runner.hpp>
#include <boost/none.hpp>

namespace nct::ml::ppe {

class HatVestPPEModelRunner : public APPEClassifier {
  typedef ChunkedBatchRunner<PPEScore, boost::none_t> ChunkedBatchRunner_t;

 public:
  explicit HatVestPPEModelRunner(std::unique_ptr<IModelInstance> &&model_instance);

  [[nodiscard]] std::vector<PPEScore> classify(frames::IBatchedFrames &batched_frames) override;

 private:
  int max_batch_size_;
  Resolution input_resolution_;

  Tensor4D<float> input_;
  Tensor2D<float> output_;

  std::unique_ptr<AFramesGPUBuffer> input_gpu_buffer_;
  std::unique_ptr<IModelIOBuffers> model_io_buffers_;
  std::unique_ptr<ChunkedBatchRunner_t> chunked_batch_runner_;
};

}
