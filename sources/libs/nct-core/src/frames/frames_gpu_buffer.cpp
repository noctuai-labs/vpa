#include "nct_core/frames/frames_gpu_buffer.hpp"

#include "cuda_runtime.h"
#include "buffer_transform_kernels.cuh"
#include <spdlog/spdlog.h>
#include <fstream>

namespace nct {

static int get_channels_per_pixel(frames::buffer::PixelType pixel_type) {
  using frames::buffer::PixelType;

  switch (pixel_type) {
    case PixelType::UINT8_RGB:
    case PixelType::FP_32_RGB:
    case PixelType::FP_32_RGB_NORMALIZED:return 3;
    case PixelType::UINT8_RGBA:return 4;
    case PixelType::UINT8_GRAY: return 1;
  }
  throw InvalidArgument(fmt::format("Invalid Pixel Type: {}", pixel_type));
}
GPUBuffer::GPUBuffer(size_t buffer_size) : buffer_size(buffer_size) {
  auto cuda_malloc_status = cudaMalloc(&buffer_ptr, buffer_size);

  if (cuda_malloc_status != cudaSuccess) {
    throw BufferAllocationError("Could not allocate cuda buffer");
  }
}

GPUBuffer::~GPUBuffer() {
  if (buffer_ptr != nullptr) {
    cudaFree(buffer_ptr);
    buffer_ptr = nullptr;
  }
}

void *GPUBuffer::get_buffer_ptr() const {
  return buffer_ptr;
}

void GPUBuffer::fill_with_data(void *cpu_buffer) {
  auto error = cudaMemcpy(buffer_ptr, cpu_buffer, buffer_size, cudaMemcpyHostToDevice);

  if (error != cudaSuccess) {
    throw BufferFillError("Could not move data to GPU buffer");
  }
}

void GPUBuffer::save_to_file(const std::string &path) {
  auto cpu_temp_buffer = malloc(buffer_size);

  auto error_code = cudaMemcpy(cpu_temp_buffer, buffer_ptr, buffer_size, cudaMemcpyDeviceToHost);

  if (error_code != cudaSuccess) {
    // throw?
  }

  std::ofstream file;
  file.open(path, std::ostream::out);
  if (file.is_open()) {
    file.write(static_cast<char *>(cpu_temp_buffer), buffer_size);
    file.close();
  }

  free(cpu_temp_buffer);
}

AFramesGPUBuffer::AFramesGPUBuffer(size_t batch_size,
                                   const Resolution &resolution,
                                   size_t element_size,
                                   size_t pixel_channels_no)
    : GPUBuffer(batch_size * resolution.width * resolution.height * element_size * pixel_channels_no),
      batch_size(batch_size), resolution(resolution) {

}

RGBFramesBuffer::RGBFramesBuffer(size_t batch_size,
                                 const Resolution &resolution) :
    AFramesGPUBuffer(batch_size, resolution, sizeof(float), PIXEL_CHANNELS_NO) {

}

RGBFloat0to1NHWCFramesGPUCompactedBuffer::RGBFloat0to1NHWCFramesGPUCompactedBuffer(uint32_t batch_size,
                                                                                   const Resolution &resolution)
    : RGBFramesBuffer(batch_size, resolution) {

}

void RGBFloat0to1NHWCFramesGPUCompactedBuffer::fill_from_gpu_frames(const FrameBuffersDescriptions &frame_buffers_descriptions) {
  auto batch_id = 0;
  auto num_elements_frame = resolution.width * resolution.height * PIXEL_CHANNELS_NO;

  for (auto &frame_buffer_description : frame_buffers_descriptions) {
    fill_hwc_rgb_buffer_from_rgb((unsigned char *) (frame_buffer_description.data_ptr),
                                 (float *) (buffer_ptr) + batch_id * num_elements_frame,
                                 resolution.width,
                                 resolution.height,
                                 frame_buffer_description.stride_bytes,
                                 get_channels_per_pixel(frame_buffer_description.pixel_type),
                                 PixelValueRange::FLOAT_0_1);
    batch_id++;
  }
}

RGBFloat0to255NHWCFramesGPUCompactedBuffer::RGBFloat0to255NHWCFramesGPUCompactedBuffer(uint32_t batch_size,
                                                                                       const Resolution &resolution) :
    RGBFramesBuffer(batch_size, resolution) {}

void RGBFloat0to255NHWCFramesGPUCompactedBuffer::fill_from_gpu_frames(const FrameBuffersDescriptions &frame_buffers_descriptions) {
  auto batch_id = 0;
  auto num_elements_frame = resolution.width * resolution.height * PIXEL_CHANNELS_NO;

  for (auto &frame_buffer_description : frame_buffers_descriptions) {
    fill_hwc_rgb_buffer_from_rgb((unsigned char *) (frame_buffer_description.data_ptr),
                                 (float *) (buffer_ptr) + batch_id * num_elements_frame,
                                 resolution.width,
                                 resolution.height,
                                 frame_buffer_description.stride_bytes,
                                 get_channels_per_pixel(frame_buffer_description.pixel_type),
                                 PixelValueRange::FLOAT_0_255);
    batch_id++;
  }
}

RGBFloat0to1NCHWFramesGPUCompactedBuffer::RGBFloat0to1NCHWFramesGPUCompactedBuffer(uint32_t batch_size,
                                                                                   const Resolution &resolution) :
    RGBFramesBuffer(batch_size, resolution) {}

void RGBFloat0to1NCHWFramesGPUCompactedBuffer::fill_from_gpu_frames(
    const AFramesGPUBuffer::FrameBuffersDescriptions &frame_buffers_descriptions
) {
  auto batch_id = 0;
  auto num_elements_frame = resolution.width * resolution.height * PIXEL_CHANNELS_NO;

  for (auto &frame_buffer_description : frame_buffers_descriptions) {
    fill_chw_rgb_buffer_from_rgb((unsigned char *) (frame_buffer_description.data_ptr),
                                 (float *) (buffer_ptr) + batch_id * num_elements_frame,
                                 resolution.width,
                                 resolution.height,
                                 frame_buffer_description.stride_bytes,
                                 get_channels_per_pixel(frame_buffer_description.pixel_type),
                                 PixelValueRange::FLOAT_0_1);
    batch_id++;
  }
}

RGBFloat0to255NCHWFramesGPUCompactedBuffer::RGBFloat0to255NCHWFramesGPUCompactedBuffer(uint32_t batch_size,
                                                                                       const Resolution &resolution) :
    RGBFramesBuffer(batch_size, resolution) {}

void RGBFloat0to255NCHWFramesGPUCompactedBuffer::fill_from_gpu_frames(
    const FrameBuffersDescriptions &frame_buffers_descriptions
) {
  auto batch_id = 0;
  auto num_elements_frame = resolution.width * resolution.height * PIXEL_CHANNELS_NO;

  for (auto &frame_buffer_description : frame_buffers_descriptions) {
    fill_chw_rgb_buffer_from_rgb((unsigned char *) (frame_buffer_description.data_ptr),
                                 (float *) (buffer_ptr) + batch_id * num_elements_frame,
                                 resolution.width,
                                 resolution.height,
                                 frame_buffer_description.stride_bytes,
                                 get_channels_per_pixel(frame_buffer_description.pixel_type),
                                 PixelValueRange::FLOAT_0_255);
    batch_id++;
  }
}

}