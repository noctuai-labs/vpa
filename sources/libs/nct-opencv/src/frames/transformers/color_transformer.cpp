//
// Created by mkuprowski on 09.09.22.
//
#include <nct_opencv/frames/transformers/color_transformer.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/exceptions.hpp>
#include <opencv2/cudaimgproc.hpp>

using namespace nct::frames::transformers::opencv;

void nct::frames::transformers::opencv::ColorTransformer::to_grayscale(const nct::frames::IBatchedFrames &src,
                                                                           nct::frames::IBatchedFrames &dst) {
  if(src.get_frame_count() != dst.get_frame_count()) {
    throw NoctuaiError("Source and destination sizes much match!");
  }

  auto batch_size = src.get_frame_count();

  for (auto src_idx = 0; src_idx < batch_size; src_idx++) {
    const auto &src_frame = dynamic_cast<const nct::frames::opencv::Frame &>(src[src_idx]);
    auto &dst_frame = dynamic_cast<nct::frames::opencv::Frame &>(dst[src_idx]);
    cv::cuda::cvtColor(src_frame.get_frame_data(),dst_frame.get_frame_data(),cv::COLOR_RGB2GRAY);
  }
}

void ColorTransformer::expand_grayscale_to_rgb(const IBatchedFrames& src, IBatchedFrames& dst){
  if(src.get_frame_count() != dst.get_frame_count()) {
    throw NoctuaiError("Source and destination sizes much match!");
  }

  auto batch_size = src.get_frame_count();

  for (auto src_idx = 0; src_idx < batch_size; src_idx++) {
    const auto &src_frame = dynamic_cast<const nct::frames::opencv::Frame &>(src[src_idx]);
    auto &dst_frame = dynamic_cast<nct::frames::opencv::Frame &>(dst[src_idx]);
    cv::cuda::cvtColor(src_frame.get_frame_data(),dst_frame.get_frame_data(),cv::COLOR_GRAY2RGB);
  }
}

void ColorTransformer::to_grayscale_in_place(IBatchedFrames& in_out_frames){

  auto batch_size = in_out_frames.get_frame_count();

  for (auto src_idx = 0; src_idx < batch_size; src_idx++) {
    auto &src_frame = dynamic_cast<const nct::frames::opencv::Frame &>(in_out_frames[src_idx]).get_frame_data();
    cv::cuda::cvtColor(src_frame,src_frame,cv::COLOR_RGB2GRAY);
  }
}