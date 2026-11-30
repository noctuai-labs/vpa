#pragma once

namespace nct {

enum class PixelValueRange {
  FLOAT_0_1,
  FLOAT_0_255
};

/**
 * A function that fills the single frame buffer from source at given parameters.
 * It performs the operations on the GPU using CUDA, so please note, that pointers
 * to the buffers should be valid GPU memory. Also keep in mind, that buffers should
 * The output output buffer is packed with stride beeing equal to width of the frame.
 * Output format is HWC
 *
 * CHANNEL_VALUE = 0 - 1 FLOAT (without any normalization, just converts 0-255 to 0-1)
 * INPUT_BUFFER - must be RGB(A) buffer, stored in HWC (function can handle stride that is different than width).
 * Input channels must be stored in 8 bytes format.
 *
 * @param input_buffer source buffer beginning pointer
 * @param output_buffer output buffer beginning pointer
 * @param width frame width
 * @param height frame height
 * @param stride_bytes stride size (for more info, please check: https://docs.microsoft.com/en-us/windows/win32/medfound/image-stride)
 * @param input_channels_per_pixel
 */
void fill_hwc_rgb_buffer_from_rgb(unsigned char *input_buffer,
                                  float *output_buffer,
                                  int width,
                                  int height,
                                  int stride_bytes,
                                  int input_channels_per_pixel,
                                  PixelValueRange pixel_value_range);

void fill_chw_rgb_buffer_from_rgb(unsigned char *input_buffer,
                                  float *output_buffer,
                                  int width,
                                  int height,
                                  int stride_bytes,
                                  int input_channels_per_pixel,
                                  PixelValueRange pixel_value_range);
}