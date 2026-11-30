#pragma once

#include <nct_core/frames/frames.hpp>
#include <opencv4/opencv2/core.hpp>
#include <opencv2/core/cuda.hpp>

namespace nct::frames::opencv {

class Frame : public AFrame {
 public:
  explicit Frame(const buffer::BufferFromStream &buffer_from_stream);
  explicit Frame(const std::string &path, const StreamUUID &stream_uuid);
  explicit Frame(const cv::cuda::GpuMat &existing_mat, const StreamUUID &stream_uuid);
  explicit Frame(const Resolution &resolution, buffer::PixelType pixel_type, const StreamUUID &source_uuid);

  [[nodiscard]] Resolution get_resolution() const override;
  [[nodiscard]] buffer::Description get_buffer_description() const override;
  std::unique_ptr<AFrame> subframe(const AbsoluteBox &roi) override;
  const cv::cuda::GpuMat &get_frame_data() const { return mat; };
  void save_to_file(const std::string &filename, const int quality) const override;
  cv::cuda::GpuMat &get_frame_data() { return mat; };
  Frame clone() const;

 private:
  cv::cuda::GpuMat mat;
  buffer::Description buffer_description;
};

class BatchedFrames : public IBatchedFrames {
 public:
  BatchedFrames() = default;
  explicit BatchedFrames(const int frames_number);
  explicit BatchedFrames(std::vector<Frame> &&frames);
  explicit BatchedFrames(const std::vector<buffer::BufferFromStream> &buffers);
  explicit BatchedFrames(int batch_size, const Resolution &resolution, buffer::PixelType pixel_type);

  const AFrame &operator[](int index) const override;
  AFrame &operator[](int index) override;
  [[nodiscard]] const AFrame &operator[](const StreamUUID &uuid) const override;
  [[nodiscard]] AFrame &operator[](const StreamUUID &uuid) override;
  std::vector<buffer::Description> get_buffer_descriptions() const override;
  std::unique_ptr<IBatchedFrames> get_chunk(int begin_idx, int end_idx) const override;
  size_t get_frame_count() const override { return frames.size(); };
  void add_frame(const AFrame &frame) override;
  void save_to_files(const std::string &prefix, const int quality) const override;
  std::unique_ptr<IBatchedFrames> clone() const override;
  std::unique_ptr<IBatchedFrames> filter(const std::set<UUID, std::less<>> &streams) override;

  auto begin() { return frames.begin(); }
  auto begin() const { return frames.begin(); }
  auto end() { return frames.end(); }
  auto end() const { return frames.end(); }

 private:
  std::vector<Frame> frames;
};
}