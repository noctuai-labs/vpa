#pragma once

#include <cstdlib>
#include <vector>
#include "nct_core/geometry/primitives.hpp"
#include "nct_core/exceptions.hpp"
#include "nct_core/frames/frame_buffer_description.hpp"

#include "nct_core/frames/frames.hpp"
namespace nct {

/**
 * Class that represents the GPU CUDA allocated memory fragment.
 * Takes care about cleaning the created resource
 */
class GPUBuffer {
 public:
  /**
   * Allocates the GPU memory block using CUDA.
   * @param buffer_size buffer size in bytes
   */
  explicit GPUBuffer(size_t buffer_size);
  virtual ~GPUBuffer();

  /**
   * Returns the GPU pointer to the beginning of the allocated memory block
   * @return gpu pointer
   */
  [[nodiscard]] void *get_buffer_ptr() const;

  /**
   * Fills the gpu buffer with data.
   * Use with caution! Currently there is no mechanism to prevent from illegal memory access.
   * If you pass the buffer that is not big enough your app will most likely crash.
   *
   * TODO: Replace raw pointer with something like std::span
   */
  void fill_with_data(void *cpu_ptr);

  void save_to_file(const std::string &path);
 protected:
  void *buffer_ptr = nullptr;
  size_t buffer_size = 0;
};

/**
 * An abstract class that represents a batch of frames in GPU memory buffer.
 * The frames data in the GPU buffer are allocated in continuous manner.
 */
class AFramesGPUBuffer : public GPUBuffer {
 public:
  using FrameBuffersDescriptions = std::vector<frames::buffer::Description>;
  /**
   * Copies the data to transform it into the continuous memory block containing all the frames in batch.
   *
   * Depending on the implementation it should adjust:
   *    * Data Type
   *    * Frame Layout (HWC, CHW)
   * @param frame_buffers_descriptions specification of the input buffers.
   */
  virtual void fill_from_gpu_frames(const FrameBuffersDescriptions &frame_buffers_descriptions) = 0;

  ~AFramesGPUBuffer() override = default;
 protected:
  Resolution resolution;
  size_t batch_size = 1;
  explicit AFramesGPUBuffer(size_t batch_size,
                            const Resolution &resolution,
                            size_t element_size,
                            size_t pixel_channels_no = 3);
};

class RGBFramesBuffer : public AFramesGPUBuffer {
 public:
  explicit RGBFramesBuffer(size_t batch_size,
                              const Resolution &resolution);

 protected:
  static const uint32_t PIXEL_CHANNELS_NO = 3;
};

/**
 * Class that represents the buffer which contains the RGB float frames.
 * Frames are stored in NHWC order.
 * The buffer is compacted, which means that stride is equal to the single frame width.
 */
class RGBFloat0to1NHWCFramesGPUCompactedBuffer : public RGBFramesBuffer {
 public:
  explicit RGBFloat0to1NHWCFramesGPUCompactedBuffer(uint32_t batch_size,
                                                    const Resolution &resolution);

  void fill_from_gpu_frames(const FrameBuffersDescriptions &frame_buffers_descriptions) override;
};

class RGBFloat0to255NHWCFramesGPUCompactedBuffer : public RGBFramesBuffer {
 public:
  explicit RGBFloat0to255NHWCFramesGPUCompactedBuffer(uint32_t batch_size, const Resolution &resolution);

  void fill_from_gpu_frames(const FrameBuffersDescriptions &frame_buffers_descriptions) override;
};

class RGBFloat0to1NCHWFramesGPUCompactedBuffer : public RGBFramesBuffer {
 public:
  explicit RGBFloat0to1NCHWFramesGPUCompactedBuffer(uint32_t batch_size,
                                                    const Resolution &resolution);

  void fill_from_gpu_frames(const FrameBuffersDescriptions &frame_buffers_descriptions) override;
};

class RGBFloat0to255NCHWFramesGPUCompactedBuffer : public RGBFramesBuffer {
 public:
  explicit RGBFloat0to255NCHWFramesGPUCompactedBuffer(uint32_t batch_size, const Resolution &resolution);
  ~RGBFloat0to255NCHWFramesGPUCompactedBuffer() override = default;

  void fill_from_gpu_frames(const FrameBuffersDescriptions &frame_buffers_descriptions) override;
};

class BufferAllocationError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class BufferFillError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};
}
