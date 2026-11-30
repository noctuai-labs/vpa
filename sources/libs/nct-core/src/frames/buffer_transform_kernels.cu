#include "buffer_transform_kernels.cuh"

#include <vector>
#include <fstream>
#include <spdlog/spdlog.h>

namespace nct {

/**
 * Input buffer must be in UINT8 and RGB order.
 *
 * @param input_buffer
 * @param output_buffer
 * @param width
 * @param height
 * @param stride_bytes
 * @param input_channels_per_pixel
 */
__global__ void fill_hwc_rgb_01_buffer_from_rgb_kernel(const unsigned char *input_buffer,
                                                       float *output_buffer,
                                                       int width,
                                                       int height,
                                                       int stride_bytes,
                                                       int input_channels_per_pixel) {
  auto pixel_idx = blockIdx.x * blockDim.x + threadIdx.x;
  auto pixel_x = pixel_idx % width;
  auto pixel_y = pixel_idx / width;

  if (pixel_x < width && pixel_y < height) {
    auto input_r_channel_idx = (pixel_y * stride_bytes + pixel_x * input_channels_per_pixel);
    auto output_r_channel_idx = (pixel_y * width + pixel_x) * 3;

    output_buffer[output_r_channel_idx + 0] = static_cast<float>(input_buffer[input_r_channel_idx + 0]) / 255.0f;
    output_buffer[output_r_channel_idx + 1] = static_cast<float>(input_buffer[input_r_channel_idx + 1]) / 255.0f;
    output_buffer[output_r_channel_idx + 2] = static_cast<float>(input_buffer[input_r_channel_idx + 2]) / 255.0f;
  }
}

/**
 * Input buffer must be in UINT8 and RGB order.
 *
 * @param input_buffer
 * @param output_buffer
 * @param width
 * @param height
 * @param stride_bytes
 * @param input_channels_per_pixel
 */
__global__ void fill_hwc_rgb_0255_buffer_from_rgb_kernel(const unsigned char *input_buffer,
                                                         float *output_buffer,
                                                         int width,
                                                         int height,
                                                         int stride_bytes,
                                                         int input_channels_per_pixel) {
  auto pixel_idx = blockIdx.x * blockDim.x + threadIdx.x;
  auto pixel_x = pixel_idx % width;
  auto pixel_y = pixel_idx / width;

  if (pixel_x < width && pixel_y < height) {
    auto input_r_channel_idx = (pixel_y * stride_bytes + pixel_x * input_channels_per_pixel);
    auto output_r_channel_idx = (pixel_y * width + pixel_x) * 3;

    output_buffer[output_r_channel_idx + 0] = static_cast<float>(input_buffer[input_r_channel_idx + 0]);
    output_buffer[output_r_channel_idx + 1] = static_cast<float>(input_buffer[input_r_channel_idx + 1]);
    output_buffer[output_r_channel_idx + 2] = static_cast<float>(input_buffer[input_r_channel_idx + 2]);
  }
}

void fill_hwc_rgb_buffer_from_rgb(unsigned char *input_buffer,
                                  float *output_buffer,
                                  int width,
                                  int height,
                                  int stride_bytes,
                                  int input_channels_per_pixel,
                                  PixelValueRange pixel_value_range) {
  const auto NUM_THREADS = 1024;
  const auto NUM_BLOCKS = static_cast<int>((width * height + NUM_THREADS - 1) / NUM_THREADS);

  switch (pixel_value_range) {
    case PixelValueRange::FLOAT_0_1:
      fill_hwc_rgb_01_buffer_from_rgb_kernel<<<NUM_BLOCKS, NUM_THREADS>>>(input_buffer,
                                                                          output_buffer,
                                                                          width,
                                                                          height,
                                                                          stride_bytes,
                                                                          input_channels_per_pixel);
      break;
    case PixelValueRange::FLOAT_0_255:
      fill_hwc_rgb_0255_buffer_from_rgb_kernel<<<NUM_BLOCKS, NUM_THREADS>>>(input_buffer,
                                                                            output_buffer,
                                                                            width,
                                                                            height,
                                                                            stride_bytes,
                                                                            input_channels_per_pixel);
      break;
  }

  cudaError_t error = cudaGetLastError();
  if (error != cudaSuccess) {
    throw std::runtime_error("Launching CUDA kernel failed with error: " + std::string(cudaGetErrorString(error)));
  }
}

__global__ void fill_chw_rgb_0255_buffer_from_rgb_kernel(const unsigned char *input_buffer,
                                                         float *output_buffer,
                                                         int width,
                                                         int height,
                                                         int stride_bytes,
                                                         int input_channels_per_pixel) {
  auto pixel_idx = blockIdx.x * blockDim.x + threadIdx.x;
  auto pixel_x = pixel_idx % width;
  auto pixel_y = pixel_idx / width;

  auto num_elements_in_plane = width * height;
  if (pixel_x < width && pixel_y < height) {
    auto input_r_channel_idx = (pixel_y * stride_bytes + pixel_x * input_channels_per_pixel);
    auto output_r_channel_idx = pixel_y * width + pixel_x;

    output_buffer[output_r_channel_idx + 0 * num_elements_in_plane] =
        static_cast<float>(input_buffer[input_r_channel_idx + 0]);
    output_buffer[output_r_channel_idx + 1 * num_elements_in_plane] =
        static_cast<float>(input_buffer[input_r_channel_idx + 1]);
    output_buffer[output_r_channel_idx + 2 * num_elements_in_plane] =
        static_cast<float>(input_buffer[input_r_channel_idx + 2]);
  }
}

__global__ void fill_chw_rgb_01_buffer_from_rgb_kernel(const unsigned char *input_buffer,
                                                       float *output_buffer,
                                                       int width,
                                                       int height,
                                                       int stride_bytes,
                                                       int input_channels_per_pixel) {
  auto pixel_idx = blockIdx.x * blockDim.x + threadIdx.x;
  auto pixel_x = pixel_idx % width;
  auto pixel_y = pixel_idx / width;

  auto num_elements_in_plane = width * height;
  if (pixel_x < width && pixel_y < height) {
    auto input_r_channel_idx = (pixel_y * stride_bytes + pixel_x * input_channels_per_pixel);
    auto output_r_channel_idx = pixel_y * width + pixel_x;

    output_buffer[output_r_channel_idx + 0 * num_elements_in_plane] =
        static_cast<float>(input_buffer[input_r_channel_idx + 0]) / 255.0f;
    output_buffer[output_r_channel_idx + 1 * num_elements_in_plane] =
        static_cast<float>(input_buffer[input_r_channel_idx + 1]) / 255.0f;
    output_buffer[output_r_channel_idx + 2 * num_elements_in_plane] =
        static_cast<float>(input_buffer[input_r_channel_idx + 2]) / 255.0f;
  }
}

void fill_chw_rgb_buffer_from_rgb(unsigned char *input_buffer,
                                  float *output_buffer,
                                  int width,
                                  int height,
                                  int stride_bytes,
                                  int input_channels_per_pixel,
                                  PixelValueRange pixel_value_range) {

  const auto NUM_THREADS = 1024;
  const auto NUM_BLOCKS = static_cast<int>((width * height + NUM_THREADS - 1) / NUM_THREADS);

  switch (pixel_value_range) {
    case PixelValueRange::FLOAT_0_255:
      fill_chw_rgb_0255_buffer_from_rgb_kernel<<<NUM_BLOCKS, NUM_THREADS>>>(
          input_buffer,
          output_buffer,
          width,
          height,
          stride_bytes,
          input_channels_per_pixel);
      break;
    case PixelValueRange::FLOAT_0_1:
      fill_chw_rgb_01_buffer_from_rgb_kernel<<<NUM_BLOCKS, NUM_THREADS>>>(
          input_buffer,
          output_buffer,
          width,
          height,
          stride_bytes,
          input_channels_per_pixel
      );
      break;
  }

  cudaError_t error = cudaGetLastError();
  if (error != cudaSuccess) {
    throw std::runtime_error("Launching CUDA kernel failed with error: " + std::string(cudaGetErrorString(error)));
  }
}
}