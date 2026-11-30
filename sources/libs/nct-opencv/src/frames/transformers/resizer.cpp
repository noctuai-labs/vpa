#include "nct_opencv/frames/transformers/resizer.hpp"
#include "nct_opencv/frames/frames.hpp"
#include "nct_core/frames/transformers/resizer.hpp"
#include <nct_core/exceptions.hpp>
#include <opencv4/opencv2/cudaimgproc.hpp>
#include <opencv4/opencv2/cudawarping.hpp>
#include <nct_core/log.hpp>

namespace nct::frames::opencv {

const Frame &get_opencv_frame(const AFrame &frame) {
  try {
    return dynamic_cast<const Frame &>(frame);
  } catch (std::bad_cast &) {
    throw InvalidArgument("Expected Opencv frame to be passed");
  }
}

Frame &get_opencv_frame(AFrame &frame) {
  try {
    return dynamic_cast<Frame &>(frame);
  } catch (std::bad_cast &) {
    throw InvalidArgument("Expected Opencv frame to be passed");
  }
}

cv::InterpolationFlags to_cv_interpolation_flags(Interpolation method) {
  switch (method) {
    case Interpolation::BILINEAR:
      return cv::INTER_LINEAR;
    case Interpolation::BICUBIC:
      return cv::INTER_CUBIC;
    case Interpolation::AREA:
      return cv::INTER_AREA;
    case Interpolation::NEAREST:
      return cv::INTER_NEAREST;
  }

  Log::warn("OpenCV", "Invalid interpolation method, switching back to interpolation BILINEAR");
  return cv::INTER_LINEAR;
};

GeometryTransformerPtr StraightforwardResizer::resize(const AFrame &src, AFrame &dst,
                                                      Interpolation interpolation) const {
  auto src_frame = get_opencv_frame(src);
  auto dst_frame = get_opencv_frame(dst);

  auto src_mat = src_frame.get_frame_data();
  auto dst_mat = dst_frame.get_frame_data();

  cv::cuda::resize(src_mat, dst_mat, dst_mat.size(), 0, 0, to_cv_interpolation_flags(interpolation));

  dst.source_stream_uuid = src.source_stream_uuid;
  dst.timestamp = src.timestamp;

  return std::make_unique<StraightforwardResizedGeometryTransformer>(src.get_resolution(), dst.get_resolution());
}

AbsoluteBox MaintainAspectRatioResizer::calculate_content_placement(const AFrame &src, AFrame &dst) const {
  const auto src_resolution = src.get_resolution();
  const auto dst_resolution = dst.get_resolution();

  const auto horizontal_gain = static_cast<float>(src_resolution.width) / dst_resolution.width;
  const auto vertical_gain = static_cast<float>(src_resolution.height) / dst_resolution.height;

  if (horizontal_gain > vertical_gain) {
    const auto y_padding = (dst_resolution.height - src_resolution.height / vertical_gain) / 2;
    return AbsoluteBox(
        AbsolutePoint(0, y_padding),
        AbsolutePoint(dst_resolution.width,
                      std::min(dst_resolution.height - static_cast<int>(std::floor(y_padding)), dst_resolution.width)));
  } else {
    const auto x_padding = (dst_resolution.width - src_resolution.width / horizontal_gain) / 2;
    return AbsoluteBox(
        AbsolutePoint(x_padding, 0),
        AbsolutePoint(std::min(dst_resolution.width - static_cast<int>(std::floor(x_padding)), dst_resolution.width),
                      dst_resolution.height));
  }
}

GeometryTransformerPtr MaintainAspectRatioResizer::resize(const AFrame &src, AFrame &dst,
                                                          Interpolation interpolation) const {
  const auto src_frame = get_opencv_frame(src);
  auto dst_frame = get_opencv_frame(dst);

  auto placement = calculate_content_placement(src, dst);

  const auto &src_mat = src_frame.get_frame_data();
  auto dst_mat = dst_frame.get_frame_data();
  dst_mat.setTo(cv::Scalar(0, 0, 0));  // For now padded areas are black

  auto dst_placement_mat = dst_mat(cv::Range(placement.y1, placement.y2), cv::Range(placement.x1, placement.x2));

  cv::cuda::resize(src_mat, dst_placement_mat, dst_placement_mat.size(), 0, 0,
                   to_cv_interpolation_flags(interpolation));

  dst.source_stream_uuid = src.source_stream_uuid;
  dst.timestamp = src.timestamp;

  return std::make_unique<MaintainAspectRatioGeometryTransformer>(src.get_resolution(), dst.get_resolution());
}

GeometryTransformerPtr MaintainAspectRatioBottomRightPadResizer::resize(const AFrame &src, AFrame &dst,
                                                                        Interpolation interpolation) const {
  const auto src_frame = get_opencv_frame(src);
  auto dst_frame = get_opencv_frame(dst);

  auto placement = calculate_content_placement(src, dst);

  const auto &src_mat = src_frame.get_frame_data();
  auto dst_mat = dst_frame.get_frame_data();

  // Padding used in original implementation
  constexpr int pad_value = 114;
  dst_mat.setTo(cv::Scalar(pad_value, pad_value, pad_value));

  auto dst_placement_mat = dst_mat(cv::Range(placement.y1, placement.y2), cv::Range(placement.x1, placement.x2));

  cv::cuda::resize(src_mat, dst_placement_mat, dst_placement_mat.size(), 0, 0,
                   to_cv_interpolation_flags(interpolation));

  dst.source_stream_uuid = src.source_stream_uuid;
  dst.timestamp = src.timestamp;

  return std::make_unique<AspectRatioBottomRightPadGeometryTransformer>(src.get_resolution(), dst.get_resolution());
}

AbsoluteBox MaintainAspectRatioBottomRightPadResizer::calculate_content_placement(const AFrame &src, AFrame &dst) {
  const auto src_resolution = src.get_resolution();
  const auto dst_resolution = dst.get_resolution();

  const auto min_shape_ratio =
      std::min(static_cast<float>(dst_resolution.height) / static_cast<float>(src_resolution.height),
               static_cast<float>(dst_resolution.width) / static_cast<float>(src_resolution.width));

  // We only pad bottom-right of the image
  const auto x1 = 0;
  const auto y1 = 0;

  // static_cast<int> will apply floor-rounding
  const auto x2 = static_cast<int>(min_shape_ratio * static_cast<float>(src_resolution.width));
  const auto y2 = static_cast<int>(min_shape_ratio * static_cast<float>(src_resolution.height));

  return AbsoluteBox(AbsolutePoint(x1, y1), AbsolutePoint(x2, y2));
}
}
