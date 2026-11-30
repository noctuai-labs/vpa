#pragma once

#include <nct_core/plugin/workload.hpp>
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/camera_info.hpp>
#include <nct_core/frames/transformers/resizer.hpp>

#include <optional>
#include <string>

namespace nct::ml {

class JpegSinkWorkload : public AWorkload {
 public:
  explicit JpegSinkWorkload();

 private:
  const int max_batch_size_ = 100;
  const Resolution output_res_ = Resolution(1280, 720);
  const std::string output_dir_;
  const int jpeg_quality_;
  const int frame_number_digits_;

  std::unique_ptr<frames::IBatchedFrames> stored_frames_;
  std::unique_ptr<frames::IResizer> resizer_;

  void initialize() override;
  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer& batch_buffer) override;
  std::string frame_number_to_string(const std::optional<int>& frame_nr);
};
}