#pragma once
#include "nvbufsurface.h"
#include "nvbufsurftransform.h"

#include <nct_core/frames/frames.hpp>
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/exceptions.hpp>

#include <memory>

namespace nct::frames::deepstream {

class SurfaceBuffer {
 public:
  explicit SurfaceBuffer(NvBufSurface *nv_buf_surface);
  virtual ~SurfaceBuffer();

  void transform_into(SurfaceBuffer &target);
  int get_batch_size() const;
 private:
  /**
   * Not owning pointer.
   */
  NvBufSurface *nv_buf_surface_;
  bool mapped = false;

  void map_for_reading();
  void unmap();
};

class SurfaceRGBBuffer : public SurfaceBuffer {
 public:
  static std::unique_ptr<SurfaceRGBBuffer> create(int batch_size, Resolution resolution);

  ~SurfaceRGBBuffer() override;
  SurfaceRGBBuffer(const SurfaceRGBBuffer &rhs) = delete;
  SurfaceRGBBuffer &operator=(const SurfaceRGBBuffer &rhs) = delete;
  SurfaceRGBBuffer(SurfaceRGBBuffer &&rhs) noexcept = delete;
  SurfaceRGBBuffer &operator=(SurfaceRGBBuffer &&rhs) noexcept = delete;

  std::vector<buffer::Description> get_buffer_descriptions() const;
 private:
  explicit SurfaceRGBBuffer(NvBufSurface *nv_buf_surface);

  /**
   * Full ownership in instance of this class.
   */
  NvBufSurface *nv_buf_rgb_surface_;
};

class SurfaceCreationError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class SurfaceTransformError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};
}