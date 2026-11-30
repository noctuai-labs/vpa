#include "nct_core/batch_buffer.hpp"
#include "nct_core/log.hpp"

namespace nct {

GstBatchBuffer::GstBatchBuffer(GstBuffer *buffer) :
    buffer(buffer) {
  memset(static_cast<void *>(&buffer_map_info), 0, sizeof(GstMapInfo));

  if (!gst_buffer_map(buffer, &buffer_map_info, GST_MAP_READ)) {
    Log::error("Failed mapping incoming gstreamer buffer");
    throw BufferReadingError("Could not map incoming buffer");
  }
}

GstBatchBuffer::~GstBatchBuffer() {
  gst_buffer_unmap(buffer, &buffer_map_info);
}

}
