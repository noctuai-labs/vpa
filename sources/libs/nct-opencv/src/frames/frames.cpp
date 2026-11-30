#include "nct_opencv/frames/frames.hpp"

#include <opencv2/imgcodecs.hpp>
#include <opencv2/cudaimgproc.hpp>

#include <nct_core/log.hpp>
#include <nct_core/utils/filesystem.hpp>

#include <fmt/format.h>

#include <execution>

namespace nct::frames::opencv {

static int to_mat_type(const buffer::PixelType &pixel_type);
static buffer::PixelType to_pixel_type(int type);
constexpr std::string_view LOG_TAG = "OpenCVFrame";

cv::cuda::GpuMat create_from_buffer_description(const buffer::Description &buffer_description);
cv::cuda::GpuMat read_from_file(const std::string &path);
buffer::Description get_buffer_description_from_existing_mat(const cv::cuda::GpuMat &mat);

Frame::Frame(const buffer::BufferFromStream &buffer_from_stream)
    : AFrame(buffer_from_stream.stream_uuid, buffer_from_stream.timestamp),
      mat(create_from_buffer_description(buffer_from_stream.description)),
      buffer_description(buffer_from_stream.description) {}

Frame::Frame(const std::string &path, const StreamUUID &stream_uuid)
    : AFrame(stream_uuid),
      mat(read_from_file(path)),
      buffer_description(get_buffer_description_from_existing_mat(mat)) {}

Frame::Frame(const cv::cuda::GpuMat &existing_mat, const StreamUUID &stream_uuid)
    : AFrame(stream_uuid), mat(existing_mat), buffer_description(get_buffer_description_from_existing_mat(mat)) {}

Frame::Frame(const Resolution &resolution, buffer::PixelType pixel_type, const StreamUUID &source_uuid)
    : AFrame(source_uuid),
      mat(cv::cuda::GpuMat(resolution.height, resolution.width, to_mat_type(pixel_type))),
      buffer_description(get_buffer_description_from_existing_mat(mat)) {}

Resolution Frame::get_resolution() const { return buffer_description.resolution; }

buffer::Description frames::opencv::Frame::get_buffer_description() const {
  return get_buffer_description_from_existing_mat(mat);
}

void Frame::save_to_file(const std::string &filename, const int quality) const {
  Log::debug(LOG_TAG, fmt::format("Saving frame [id: {}], to {}", source_stream_uuid, filename));

  cv::Mat temp_cpu_mat;
  mat.download(temp_cpu_mat);

  cv::cvtColor(temp_cpu_mat, temp_cpu_mat, cv::COLOR_BGR2RGB);

  Filesystem::create_dir_path_if_missing(filename);
  cv::imwrite(filename, temp_cpu_mat, {cv::IMWRITE_JPEG_QUALITY, quality});
}

Frame Frame::clone() const { return Frame(mat.clone(), source_stream_uuid); }

std::unique_ptr<AFrame> Frame::subframe(const AbsoluteBox &roi) {
  return std::make_unique<Frame>(mat(cv::Range(roi.y1, roi.y2), cv::Range(roi.x1, roi.x2)), source_stream_uuid);
}

BatchedFrames::BatchedFrames(const std::vector<buffer::BufferFromStream> &buffers) {
  std::transform(buffers.begin(), buffers.end(), std::back_inserter(frames),
                 [](const buffer::BufferFromStream &buffer) { return Frame(buffer); });
}

BatchedFrames::BatchedFrames(int batch_size, const Resolution &resolution, buffer::PixelType pixel_type) {
  if (batch_size <= 0) {
    throw InvalidArgument(fmt::format("Cannot create batched frames of size: {}", batch_size));
  }

  for (auto i = 0; i < batch_size; i++) {
    frames.emplace_back(resolution, pixel_type, fmt::format("stream_{}", i));
  }
}

BatchedFrames::BatchedFrames(const int frames_number) : frames{} { frames.reserve(frames_number); }

BatchedFrames::BatchedFrames(std::vector<Frame> &&frames) : frames(std::move(frames)) {}

cv::cuda::GpuMat create_from_buffer_description(const buffer::Description &buffer_description) {
  auto &resolution = buffer_description.resolution;

  switch (buffer_description.memory_type) {
    case buffer::MemoryType::CPU: {
      cv::cuda::GpuMat gpu_mat;
      auto cpu_mat = cv::Mat(resolution.height, resolution.width, to_mat_type(buffer_description.pixel_type),
                             buffer_description.data_ptr, buffer_description.stride_bytes);
      gpu_mat.upload(cpu_mat);
      return gpu_mat;
    }
    case buffer::MemoryType::GPU:
      return cv::cuda::GpuMat(resolution.height, resolution.width, to_mat_type(buffer_description.pixel_type),
                              buffer_description.data_ptr, buffer_description.stride_bytes);
  }
  throw InvalidArgument(fmt::format("Invalid buffer memory type [{}] - cannot create buffer description",
                                    buffer_description.memory_type));
}

int to_mat_type(const buffer::PixelType &pixel_type) {
  using buffer::PixelType;
  switch (pixel_type) {
    case PixelType::UINT8_RGB:
      return CV_8UC3;
    case PixelType::UINT8_RGBA:
      return CV_8UC4;
    case PixelType::UINT8_GRAY:
      return CV_8UC1;
    case PixelType::FP_32_RGB:
    case PixelType::FP_32_RGB_NORMALIZED:
      return CV_32FC3;
  }
  throw InvalidArgument(fmt::format("Opencv pixel format [{}] is not supported", pixel_type));
}

buffer::PixelType to_pixel_type(int type) {
  using buffer::PixelType;
  switch (type) {
    case CV_8UC3:
      return PixelType::UINT8_RGB;
    case CV_8UC4:
      return PixelType::UINT8_RGBA;
    case CV_32FC3:
      return PixelType::FP_32_RGB;
    case CV_8UC1:
      return PixelType::UINT8_GRAY;
  }
  throw InvalidArgument(fmt::format("Opencv pixel format [{}] is not supported", type));
}

cv::cuda::GpuMat read_from_file(const std::string &path) {
  auto cpu_mat = cv::imread(path, cv::IMREAD_COLOR);
  cv::cvtColor(cpu_mat, cpu_mat, cv::COLOR_BGR2RGB);
  cv::cuda::GpuMat gpu_mat;

  gpu_mat.upload(cpu_mat);
  return gpu_mat;
}

buffer::Description get_buffer_description_from_existing_mat(const cv::cuda::GpuMat &mat) {
  buffer::Description description;
  description.data_ptr = (void *)mat.ptr();
  description.resolution = Resolution(mat.cols, mat.rows);
  description.memory_type = buffer::MemoryType::GPU;
  description.pixel_type = to_pixel_type(mat.type());
  description.layout = buffer::Layout::NHWC;
  description.stride_bytes = mat.step;
  return description;
}

const AFrame &BatchedFrames::operator[](int index) const { return frames[index]; }

AFrame &BatchedFrames::operator[](int index) { return frames[index]; }

std::vector<buffer::Description> BatchedFrames::get_buffer_descriptions() const {
  auto descriptions = std::vector<buffer::Description>();
  descriptions.reserve(frames.size());

  std::transform(frames.cbegin(), frames.cend(), std::back_inserter(descriptions),
                 [](const AFrame &frame) { return frame.get_buffer_description(); });
  return descriptions;
}

void BatchedFrames::add_frame(const AFrame &frame) {
  try {
    const auto &cv_frame = dynamic_cast<const Frame &>(frame);
    frames.push_back(cv_frame);
  } catch (const std::bad_cast &) {
    Log::error(LOG_TAG, "Could not cast IFrame to OpenCv frame type!");
    throw InvalidArgument("Could not cast IFrame to OpenCv frame type!");
  }
}

void BatchedFrames::save_to_files(const std::string &prefix, const int quality) const {
  std::for_each(std::execution::par, frames.begin(), frames.begin() + filled, [&prefix, quality](const Frame &frame) {
    auto filename = fmt::format("{}/{}.jpg", prefix, frame.source_stream_uuid);
    frame.save_to_file(filename, quality);
  });
}

std::unique_ptr<IBatchedFrames> BatchedFrames::clone() const {
  std::vector<Frame> cloned_frames;
  cloned_frames.reserve(frames.size());
  for (const auto &frame : frames) {
    cloned_frames.push_back(std::move(frame.clone()));
  }
  return std::make_unique<BatchedFrames>(std::move(cloned_frames));
}

std::unique_ptr<IBatchedFrames> BatchedFrames::get_chunk(int begin_idx, int end_idx) const {
  std::vector<buffer::BufferFromStream> buffers;

  for (auto i = begin_idx; i < end_idx; i++) {
    buffers.emplace_back(frames[i].get_buffer_description(), frames[i].source_stream_uuid);
  }

  return std::make_unique<BatchedFrames>(buffers);
}
const AFrame &BatchedFrames::operator[](const StreamUUID &uuid) const {
  auto iter = std::find_if(frames.begin(), frames.end(),
                           [&uuid](const Frame &frame) { return frame.source_stream_uuid == uuid; });

  if (iter == frames.end()) {
    throw InvalidArgument(fmt::format("Frame with uuid: {} is not present", uuid));
  }

  return *iter;
}

AFrame &BatchedFrames::operator[](const StreamUUID &uuid) {
  auto iter = std::find_if(frames.begin(), frames.end(),
                           [&uuid](const Frame &frame) { return frame.source_stream_uuid == uuid; });

  if (iter == frames.end()) {
    throw InvalidArgument(fmt::format("Frame with uuid: {} is not present", uuid));
  }

  return *iter;
}

std::unique_ptr<IBatchedFrames> BatchedFrames::filter(const std::set<UUID, std::less<>> &streams) {
  std::vector<Frame> filtered_frames;

  for (const auto &frame : frames) {
    if (streams.contains(frame.source_stream_uuid)) {
      filtered_frames.emplace_back(frame);
    }
  }
  return std::make_unique<BatchedFrames>(std::move(filtered_frames));
}

}