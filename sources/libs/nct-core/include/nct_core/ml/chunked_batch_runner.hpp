#pragma once
#include "model_instance.hpp"

#include <nct_core/frames/frames.hpp>
#include <nct_core/common.hpp>

#include <type_traits>
#include <functional>

namespace nct::ml {

struct ChunkedIndices {
  int begin;
  int end;

  [[nodiscard]] int get_batch_size() const { return end - begin; }
  bool operator==(const ChunkedIndices &rhs) const { return begin == rhs.begin && end == rhs.end; }
  bool operator!=(const ChunkedIndices &rhs) const { return !(rhs == *this); }
};

template<typename ResultT, typename SettingsT>
class IInferenceHelper {
 public:
  virtual ~IInferenceHelper() = default;
  virtual void pre_inference(const frames::IBatchedFrames &input_frames_chunk) = 0;
  virtual std::vector<ResultT> post_inference(const ChunkedIndices &indices,
                                              const std::vector<SettingsT> &settings) = 0;
};

template<typename ResultT, typename SettingsT>
class ChunkedBatchRunner {
 public:
  explicit ChunkedBatchRunner(const std::shared_ptr<IInferenceHelper<ResultT, SettingsT>> &inference_helper) :
      inference_helper_(inference_helper) {}

  explicit ChunkedBatchRunner(std::shared_ptr<IInferenceHelper<ResultT, SettingsT>> &&inference_helper) :
      inference_helper_(std::move(inference_helper)) {}

  [[nodiscard]] std::vector<ResultT> run(IModelInstance &model_instance,
                                         IModelIOBuffers &io_buffers,
                                         const frames::IBatchedFrames &frames,
                                         const std::vector<SettingsT> &inference_settings) const {
    size_t max_batch_size = model_instance.model_settings.get_max_batch_size();
    auto batch_size = frames.get_frame_count();
    auto result = std::vector<ResultT>();
    result.reserve(batch_size);

    for (auto start_index = 0; start_index < batch_size; start_index += max_batch_size) {
      auto end_index = std::min(start_index + max_batch_size, batch_size);

      auto chunked_indices = ChunkedIndices{start_index, static_cast<int>(end_index)};
      auto frames_to_process = frames.get_chunk(start_index, end_index);

      inference_helper_->pre_inference(*frames_to_process);
      model_instance.run(io_buffers, chunked_indices.get_batch_size());

      auto partial_result = inference_helper_->post_inference(chunked_indices, inference_settings);
      result.insert(result.end(), partial_result.begin(), partial_result.end());
    }

    return result;
  }

 private:
  std::shared_ptr<IInferenceHelper<ResultT, SettingsT>> inference_helper_;
};

}