#pragma once

#include <nct_core/exceptions.hpp>

#include "nvbufsurface.h"
#include "nvbufsurftransform.h"

#include <array>
#include <fmt/format.h>

namespace nct::frames::deepstream {

static NvBufSurfTransformRect create_default_transform_rect(const NvBufSurfaceParams &surface_params) {
  NvBufSurfTransformRect transform_rect;
  transform_rect.top = 0;
  transform_rect.left = 0;
  transform_rect.width = surface_params.width;
  transform_rect.height = surface_params.height;
  return transform_rect;
}

template<size_t max_batch_size>
class StraightforwardTransformParams {
 public:
  StraightforwardTransformParams(int batch_size, NvBufSurface *input, NvBufSurface *target) {
    if (batch_size > max_batch_size) {
      throw nct::InvalidArgument(fmt::format("Requested batch size({}) is greater than maximum allowed ({})",
                                                 batch_size,
                                                 max_batch_size));
    }

    transform_params.transform_flip = NvBufSurfTransform_None;
    transform_params.transform_filter = NvBufSurfTransformInter_Default;
    transform_params.transform_flag = transform_flags;

    for (int i = 0; i < batch_size; i++) {
      src_rects[i] = create_default_transform_rect(input->surfaceList[i]);
      dst_rects[i] = create_default_transform_rect(target->surfaceList[i]);
    }

    transform_params.src_rect = src_rects.data();
    transform_params.dst_rect = dst_rects.data();
  }

  NvBufSurfTransformParams *get_nvbufsurface_transform_params() {
    return &transform_params;
  }
 private:
  static constexpr auto
      transform_flags = NVBUFSURF_TRANSFORM_FILTER | NVBUFSURF_TRANSFORM_CROP_SRC | NVBUFSURF_TRANSFORM_CROP_DST;

  NvBufSurfTransformParams transform_params;
  std::array<NvBufSurfTransformRect, max_batch_size> src_rects;
  std::array<NvBufSurfTransformRect, max_batch_size> dst_rects;
};

}
