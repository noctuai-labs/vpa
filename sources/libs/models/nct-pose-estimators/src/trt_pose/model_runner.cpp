#include "nct_pose_estimators/trt_pose/model_runner.hpp"
#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/resizer.hpp>
#include "logging.hpp"

namespace nct::ml::pose {

[[nodiscard]] Tensor4D<float> create_paf_tensor(int max_batch_size, const TRTPoseModelConfig &model_config) {
  const auto &paf_res = model_config.paf_resolution;
  return Tensor4D<float>(
      max_batch_size,
      2 * model_config.num_joints,
      paf_res.height,
      paf_res.width
  );
}

[[nodiscard]] Tensor4D<float> create_cmap_tensor(int max_batch_size, const TRTPoseModelConfig &model_config) {
  const auto &cmap_res = model_config.cmap_resolution;
  return Tensor4D<float>(
      max_batch_size,
      model_config.num_body_parts,
      cmap_res.height,
      cmap_res.width
  );
}

[[nodiscard]] Tensor4D<float> create_input_tensor(int max_batch_size,
                                                  const TRTPoseModelConfig &model_config,
                                                  float *gpu_buffer_ptr) {
  const auto &input_res = model_config.input_resolution;
  return Tensor4D<float>(
      max_batch_size,
      input_res.width,
      input_res.height,
      3
  );
}

[[nodiscard]] std::unique_ptr<frames::IBatchedFrames> create_transformed_frames(int max_batch_size,
                                                                                const TRTPoseModelConfig &model_config) {
  return std::make_unique<frames::opencv::BatchedFrames>(max_batch_size,
                                                         model_config.input_resolution,
                                                         frames::buffer::PixelType::UINT8_RGB);
}

std::unique_ptr<AFramesGPUBuffer> create_gpu_input_buffer(int max_batch_size, const TRTPoseModelConfig &model_config) {
  return std::make_unique<RGBFloat0to255NCHWFramesGPUCompactedBuffer>(max_batch_size, model_config.input_resolution);
}

class TRTPoseIOBuffers : public IModelIOBuffers {
 public:
  explicit TRTPoseIOBuffers(const Tensor4D<float> &input, const Tensor4D<float> &paf, const Tensor4D<float> &cmap)
      : input(input), paf(paf), cmap(cmap) {}

  std::vector<void *> gpu_buffers() const override {
    return {input.gpu_ptr(), cmap.gpu_ptr(), paf.gpu_ptr()};
  }

 private:
  const Tensor4D<float> &input;
  const Tensor4D<float> &paf;
  const Tensor4D<float> &cmap;
};

TRTPoseEstimationModelRunner::TRTPoseEstimationModelRunner(std::unique_ptr<IModelInstance> &&model_instance,
                                                           int max_batch_size,
                                                           const TRTPoseModelConfig &model_config,
                                                           const TRTPosePostprocessingConfig &postprocessing_config) :
    APoseEstimationModelRunner(std::move(model_instance)),
    input_gpu_buffer_(create_gpu_input_buffer(max_batch_size, model_config)),
    input_(create_input_tensor(max_batch_size,
                               model_config,
                               static_cast<float *>(input_gpu_buffer_->get_buffer_ptr()))),
    paf_(create_paf_tensor(max_batch_size, model_config)),
    cmap_(create_cmap_tensor(max_batch_size, model_config)),
    transformed_frames_(create_transformed_frames(max_batch_size, model_config)),
    model_io_buffers_(std::make_unique<TRTPoseIOBuffers>(input_, paf_, cmap_)),
    resizer_(std::make_unique<frames::opencv::StraightforwardResizer>()),
    postprocessor_(max_batch_size, model_config, postprocessing_config) {

  Log::debug(LOG_TAG, fmt::format("Created TRT_POSE model runner, max batch size: {}", max_batch_size));
  input_.bind_gpu(input_gpu_buffer_->get_buffer_ptr());
}

std::vector<Skeletons> TRTPoseEstimationModelRunner::estimate(const frames::IBatchedFrames &batched_frames) {
  auto batch_size = batched_frames.get_frame_count();
  auto transformations = resizer_->resize(batched_frames, *transformed_frames_, frames::Interpolation::AREA);

  input_gpu_buffer_->fill_from_gpu_frames(transformed_frames_->get_buffer_descriptions());

  model_instance->run(*model_io_buffers_, batch_size);

  paf_.to_cpu();
  cmap_.to_cpu();

  auto skeletons_batch = postprocessor_.run(batch_size, cmap_, paf_, std::vector<PostprocessingParams>(batch_size));

  auto batch_idx = 0;
  for (auto& skeletons : skeletons_batch) {
    for (auto &skeleton : skeletons) {
      skeleton.apply_point_transformation([&batch_idx, &transformations](const AbsolutePoint& point) {
        return transformations[batch_idx]->to_original(point);
      });
    }
    batch_idx++;
  }

  return skeletons_batch;
}

}