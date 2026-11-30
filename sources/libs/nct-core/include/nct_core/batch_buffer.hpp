#pragma once
#include <cstdint>
#include <memory>
#include <gst/gstbuffer.h>

#include "nct_core/exceptions.hpp"
#include "nct_core/meta/batch_meta.hpp"
#include "nct_core/frames/frames.hpp"
#include "nct_core/time.hpp"

namespace nct {

class IBatchBuffer {
 public:
  virtual ~IBatchBuffer() = default;

  /**
   * A method that returns the batch size of the buffer.
   *
   * @return number of frames with corresponding metadata in the batch
   */
  [[nodiscard]] virtual uint32_t get_batch_size() const = 0;

  virtual void merge_meta(const ml::meta::BatchMeta& to_merge) = 0;
  [[nodiscard]] virtual ml::meta::BatchMeta read_meta() const = 0;
  [[nodiscard]] virtual std::shared_ptr<frames::IBatchedFrames> get_frames() = 0;
};

/**
 * The class that represents the batch buffer.
 * Its an abstract class that is used in the project as a handy wrapper class for Gstreamer Buffer.
 *
 * It provides necessary functionality to interact with underlying GStreamer buffers.
 * The concrete classes may take different forms depending on which specific framework is in use.
 * For instance concrete implementation may use deepstream specific buffers and be compatible with it.
 */
class GstBatchBuffer : public IBatchBuffer {
 public:
  explicit GstBatchBuffer(GstBuffer *buffer);
  ~GstBatchBuffer() override;
  GstBatchBuffer(const GstBatchBuffer& rhs) = delete;
  GstBatchBuffer& operator=(const GstBatchBuffer& rhs) = delete;
  GstBatchBuffer(GstBatchBuffer&& rhs) noexcept = delete;
  GstBatchBuffer& operator=(GstBatchBuffer&& rhs) noexcept = delete;

  GstBuffer * const buffer;

 protected:
  GstMapInfo buffer_map_info = {};
};

class BufferReadingError : public NoctuaiError {
  using nct::NoctuaiError::NoctuaiError;
};

class BufferWritingError : public NoctuaiError {
  using nct::NoctuaiError::NoctuaiError;
};
}