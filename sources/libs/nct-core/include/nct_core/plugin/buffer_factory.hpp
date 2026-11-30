#pragma once
#include <gst/gst.h>
#include <memory>

namespace nct {

class IBufferFactory {
 public:
  virtual ~IBufferFactory() = default;

  [[nodiscard]] virtual std::unique_ptr<IBatchBuffer> create(GstBuffer *inbuf) = 0;
};

}