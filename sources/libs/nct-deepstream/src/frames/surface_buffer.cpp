#include "nct_deepstream/frames/surface_buffer.hpp"
#include "nct_deepstream/frames/transformation_params.hpp"

#include <nct_core/exceptions.hpp>
#include <nct_core/log.hpp>

#include <fmt/format.h>

namespace nct::frames::deepstream {

constexpr std::string_view LOG_TAG = "NVDSSurfaceBuffer";
constexpr auto MAX_BATCH_SIZE = 100;

constexpr NvBufSurfaceMemType get_supported_surface_memory_type() {
#ifdef PLATFORM_TEGRA
  return NVBUF_MEM_CUDA_DEVICE;
#else
  return NVBUF_MEM_CUDA_UNIFIED;
#endif
}

SurfaceBuffer::SurfaceBuffer(NvBufSurface *nv_buf_surface) :
    nv_buf_surface_(nv_buf_surface) {

  if (nv_buf_surface_ == nullptr) {
    throw InvalidArgument("Cannot create deepstream::surfaceBuffer from nullptr");
  }
}

void SurfaceBuffer::transform_into(SurfaceBuffer &target) {
  auto input_batch_size = nv_buf_surface_->numFilled;
  auto target_nv_buf_surface = target.nv_buf_surface_;
  auto target_batch_size = target_nv_buf_surface->batchSize;

  if (target_batch_size < input_batch_size) {
    auto
        msg = fmt::format("Invalid argument, cannot transform surface of bach size: {} into target with batch size: {}",
                          input_batch_size,
                          target_batch_size);
    Log::error(LOG_TAG, msg);
    throw SurfaceTransformError(msg);
  }

  NvBufSurfTransformConfigParams session_params{
      NvBufSurfTransformCompute_GPU,
      0,
      nullptr
  };
  auto session_transform_error = NvBufSurfTransformSetSessionParams(&session_params);

  if (session_transform_error != NvBufSurfTransformError_Success) {
    auto msg =
        fmt::format("Deepstream Surface transform session set params failed, error_code: {}", session_transform_error);
    Log::error(LOG_TAG, msg);
    throw SurfaceTransformError(msg);
  }

  auto transform_params =
      StraightforwardTransformParams<MAX_BATCH_SIZE>(input_batch_size, nv_buf_surface_, target_nv_buf_surface);
  auto transform_result =
      NvBufSurfTransform(nv_buf_surface_, target_nv_buf_surface, transform_params.get_nvbufsurface_transform_params());

  if (transform_result != NvBufSurfTransformError_Success) {
    auto msg = fmt::format("Deepstream Surface transformation failed, error_code: {}", transform_result);
    Log::error(LOG_TAG, msg);
    throw SurfaceTransformError(msg);
  }

#ifndef PLATFORM_TEGRA
  target.map_for_reading();
#endif
}

void SurfaceBuffer::map_for_reading() {
  auto map_result = NvBufSurfaceMap(nv_buf_surface_, -1, 0, NVBUF_MAP_READ);
  if (map_result != 0) {
    auto msg = fmt::format("Mapping deepstream buffer for read failed, error code: {}", map_result);
    Log::error(LOG_TAG, msg);
    throw SurfaceTransformError(msg);
  }
  mapped = true;
}

SurfaceBuffer::~SurfaceBuffer() {
  if (mapped) unmap();
}

void SurfaceBuffer::unmap() {
  auto unmap_result = NvBufSurfaceUnMap(nv_buf_surface_, -1, 0);

  if (unmap_result != 0) {
    Log::error(LOG_TAG, fmt::format("Cannot unmap the nvbufsurface"));
    abort();
  }

  mapped = false;
}

int SurfaceBuffer::get_batch_size() const {
  return nv_buf_surface_->numFilled;
}

SurfaceRGBBuffer::SurfaceRGBBuffer(NvBufSurface *nv_buf_surface) :
    SurfaceBuffer(nv_buf_surface), nv_buf_rgb_surface_(nv_buf_surface) {
}

SurfaceRGBBuffer::~SurfaceRGBBuffer() {
  if (nv_buf_rgb_surface_ != nullptr) {
    auto destroy_ret_code = NvBufSurfaceDestroy(nv_buf_rgb_surface_);

    if (destroy_ret_code != 0) {
      Log::error(LOG_TAG, fmt::format("Failed to destroy deepstream BufSurface. Error code: [{}]", destroy_ret_code));
      abort();
    }
  }
}

std::unique_ptr<SurfaceRGBBuffer> SurfaceRGBBuffer::create(int batch_size, nct::Resolution resolution) {
  auto create_params = NvBufSurfaceCreateParams{
      0,
      static_cast<uint32_t>(resolution.width),
      static_cast<uint32_t>(resolution.height),
      0,
      true,
      NVBUF_COLOR_FORMAT_RGB,
      NVBUF_LAYOUT_PITCH,
      get_supported_surface_memory_type()
  };

  NvBufSurface *nv_buf_surface;
  auto create_ret_code = NvBufSurfaceCreate(&nv_buf_surface, batch_size, &create_params);

  if (create_ret_code != 0) {
    Log::error(LOG_TAG, fmt::format("Failed to create deepstream BufSurface. Error code: [{}]", create_ret_code));
    throw SurfaceCreationError("Could not create intermediate NvBufSurfaceBuffer");
  }

  // not calling std::make_unique because RGBBuffer constructor is private in this context
  return std::unique_ptr<SurfaceRGBBuffer>(new SurfaceRGBBuffer(nv_buf_surface));
}

std::vector<buffer::Description> SurfaceRGBBuffer::get_buffer_descriptions() const {
  const auto batch_size = get_batch_size();
  std::vector<buffer::Description> descriptions(batch_size);

  // The implementation of the RGBSurface takes care that only first plane is filled (we don't need any other plane).
  buffer::Description temp_description;
  for (auto i = 0; i < batch_size; i++) {
    const auto &nvds_frame = nv_buf_rgb_surface_->surfaceList[i];
#ifdef PLATFORM_TEGRA
    temp_description.data_ptr = nvds_frame.dataPtr;
    temp_description.resolution = Resolution(nvds_frame.planeParams.width[0],
               nvds_frame.planeParams.height[0]);
    temp_description.memory_type = buffer::MemoryType::GPU;
    temp_description.pixel_type = buffer::PixelType::UINT8_RGB;
    temp_description.layout = buffer::Layout::NHWC;
    temp_description.stride_bytes = nvds_frame.planeParams.pitch[0];
#else
    temp_description.data_ptr = nvds_frame.mappedAddr.addr[0];
    temp_description.resolution = Resolution(nvds_frame.planeParams.width[0],
                                             nvds_frame.planeParams.height[0]);
    temp_description.memory_type = buffer::MemoryType::GPU;
    temp_description.pixel_type = buffer::PixelType::UINT8_RGB;
    temp_description.layout = buffer::Layout::NHWC;
    temp_description.stride_bytes = nvds_frame.planeParams.pitch[0];
#endif
    descriptions[i] = temp_description;
  }

  return descriptions;
}

}
