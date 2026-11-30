#pragma once
#include "nct_core/geometry/primitives.hpp"
#include "frame_buffer_description.hpp"
#include "nct_core/camera_info.hpp"
#include "nct_core/exceptions.hpp"
#include "nct_core/time.hpp"
#include "nct_core/utils/uuid.hpp"

#include <vector>
#include <memory>
#include <set>
#include <optional>

namespace nct::frames {

namespace buffer {
enum class Layout { NHWC, NCHW };

enum class MemoryType { CPU, GPU };

enum class PixelType {
  FP_32_RGB,             // value range [0.0, 255.0]
  FP_32_RGB_NORMALIZED,  // value range [0.0, 1.0]
  UINT8_RGB,
  UINT8_RGBA,
  UINT8_GRAY
};

struct Description {
  void *data_ptr = nullptr;
  Resolution resolution = Resolution(0, 0);
  MemoryType memory_type = MemoryType::GPU;
  PixelType pixel_type = PixelType::UINT8_RGB;
  Layout layout = Layout::NCHW;
  size_t stride_bytes = 0;

  Description() = default;

  Description(void *data_pointer, Resolution image_resolution, MemoryType memory_buffer_type, PixelType image_data_type,
              Layout memory_layout, size_t stride_in_bytes) {
    data_ptr = data_pointer;
    resolution = image_resolution;
    memory_type = memory_buffer_type;
    pixel_type = image_data_type;
    layout = memory_layout;
    stride_bytes = stride_in_bytes;
  }

  void operator=(const Description &other) {
    data_ptr = other.data_ptr;
    resolution = other.resolution;
    memory_type = other.memory_type;
    pixel_type = other.pixel_type;
    layout = other.layout;
    stride_bytes = other.stride_bytes;
  }
};

struct BufferFromStream {
  Description description;
  StreamUUID stream_uuid;
  datetime::Timestamp timestamp;

  explicit BufferFromStream(const Description &description_, const StreamUUID &stream_uuid_,
                            const datetime::Timestamp &timestamp_ = datetime::now())
      : description(description_), stream_uuid(stream_uuid_), timestamp(timestamp_) {}
};
}

/**
 * Represents the single frame from batch.
 * (Without any context of the stream which it came from).
 */
class AFrame {
 public:
  explicit AFrame(const StreamUUID &stream_uuid, const datetime::Timestamp &timestamp = datetime::now())
      : source_stream_uuid(stream_uuid), timestamp(timestamp) {}

  virtual ~AFrame() = default;

  StreamUUID source_stream_uuid;
  datetime::Timestamp timestamp;

  [[nodiscard]] virtual Resolution get_resolution() const = 0;
  [[nodiscard]] virtual buffer::Description get_buffer_description() const = 0;
  [[nodiscard]] virtual std::unique_ptr<AFrame> subframe(const AbsoluteBox &roi) = 0;
  virtual void save_to_file(const std::string &filename, const int quality) const = 0;
};

/**
 * Represents the batch of frames.
 * Indexing here is simply 0-N. Without any context of StreamID or CameraUUID.
 */
class IBatchedFrames {
 public:
  virtual ~IBatchedFrames() = default;

  [[nodiscard]] virtual const AFrame &operator[](int index) const = 0;
  [[nodiscard]] virtual AFrame &operator[](int index) = 0;
  [[nodiscard]] virtual const AFrame &operator[](const StreamUUID &uuid) const = 0;
  [[nodiscard]] virtual AFrame &operator[](const StreamUUID &uuid) = 0;
  [[nodiscard]] virtual std::vector<buffer::Description> get_buffer_descriptions() const = 0;
  [[nodiscard]] virtual size_t get_frame_count() const = 0;
  [[nodiscard]] virtual std::unique_ptr<IBatchedFrames> get_chunk(int begin_idx, int end_idx) const = 0;
  virtual void add_frame(const AFrame &frame) = 0;
  virtual void save_to_files(const std::string &prefix, const int quality) const = 0;
  virtual std::unique_ptr<IBatchedFrames> clone() const = 0;
  virtual std::unique_ptr<IBatchedFrames> filter(const std::set<UUID, std::less<>> &streams) { return nullptr; };

  uint32_t filled = 0;
};

class BufferReadingError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};
}