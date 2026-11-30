#pragma once

namespace nct {

enum class BufferMemoryLayout {
  NHWC, NCHW
};

struct FrameBufferDesctiption {
  void* data_ptr;
  BufferMemoryLayout layout;
  int channels_per_pixel;
  int pitch;
};

}