#include "nct_opencv/frames/transformers/extractor.hpp"
#include "nct_opencv/frames/frames.hpp"

#include <memory>

#include <opencv4/opencv2/cudawarping.hpp>
#include <fmt/format.h>

namespace nct::frames::opencv {

using cv::cuda::GpuMat;

void extract_regions_from_frame(const AFrame &source_frame,
                                const BoxesToExtract &boxes_to_extract,
                                std::vector<Frame> &output_frames) {
  const auto &src_cv_frame = dynamic_cast<const Frame &>(source_frame);
  const auto &source_mat = src_cv_frame.get_frame_data();

  for (const auto &box : boxes_to_extract) {
    cv::cuda::GpuMat crop = source_mat(cv::Rect_<int>(box.top_left.x, box.top_left.y, box.width, box.height));
    output_frames.emplace_back(crop,source_frame.source_stream_uuid);
  }
}

std::unique_ptr<IBatchedFrames> Extractor::extract_regions(const AFrame &source_frame,
                                                           const BoxesToExtract &boxes_to_extract) {
  auto frames = std::vector<Frame>();
  extract_regions_from_frame(source_frame, boxes_to_extract, frames);
  return std::make_unique<BatchedFrames>(std::move(frames));
}

std::unique_ptr<IBatchedFrames> Extractor::extract_regions(const IBatchedFrames &source_batch,
                                                           const std::vector<BoxesToExtract> &regions_to_extract) {
  auto frames = std::vector<Frame>();
  auto batch_size = source_batch.get_frame_count();

  if (batch_size != regions_to_extract.size()) {
    throw InvalidArgument(fmt::format("Size source frames batch and vector of regions don't match. Got {} and {}.",
                                      source_batch.get_frame_count(),
                                      regions_to_extract.size()));
  }

  for (auto batch_index = 0; batch_index < batch_size; batch_index++) {
    auto source_frame = dynamic_cast<const Frame &>(source_batch[batch_index]);
    extract_regions_from_frame(source_frame, regions_to_extract[batch_index], frames);
  }

  return std::make_unique<BatchedFrames>(std::move(frames));
}

}