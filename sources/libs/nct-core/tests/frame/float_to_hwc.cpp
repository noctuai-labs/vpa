#include <gtest/gtest.h>
#include <cuda_runtime.h>

#include <nct_core/frames/frames_gpu_buffer.hpp>
#include <nct_core/gpu/cuda_buffer.hpp>

namespace nct {

using frames::buffer::PixelType;
using frames::buffer::Layout;
using frames::buffer::MemoryType;

const Resolution TEST_RESOLUTION(3, 2);
constexpr int RGB_CHANNELS_NUM = 3;
constexpr int RGBA_CHANNELS_NUM = 4;

const int SHORT_INPUT_FRAME_PITCH = 3;

uint8_t RGB_INPUT_FRAME[2][3][3] =
    {
        {{11, 12, 13}, {14, 15, 16}, {17, 18, 19}},
        {{21, 22, 23}, {24, 25, 26}, {27, 28, 29}}
    };
uint8_t RGB_INPUT_FRAME_2[2][3][3] =
    {
        {{111, 112, 113}, {114, 115, 116}, {117, 118, 119}},
        {{121, 122, 123}, {124, 125, 126}, {127, 128, 129}}
    };
const size_t RGB_INPUT_FRAME_SIZE = 2 * 3 * 3;

uint8_t RGBA_INPUT_FRAME[2][3][4] =
    {
        {{11, 12, 13, 99}, {14, 15, 16, 99}, {17, 18, 19, 99}},
        {{21, 22, 23, 99}, {24, 25, 26, 99}, {27, 28, 29, 99}}
    };
const size_t RGBA_INPUT_FRAME_SIZE = 2 * 3 * 4;

uint8_t RGB_INPUT_FRAME_LONGER_STRIDE[2][4][3] =
    {
        {{11, 12, 13}, {14, 15, 16}, {17, 18, 19}, {99, 99, 99}},
        {{21, 22, 23}, {24, 25, 26}, {27, 28, 29}, {99, 99, 99}}
    };
const size_t RGB_INPUT_FRAME_LONGER_STRIDE_SIZE = 2 * 5 * 3;
const int RGB_INPUT_FRAME_LONGER_STRIDE_PITCH = 4;

uint8_t RGBA_INPUT_FRAME_LONGER_STRIDE[2][5][4] =
    {
        {{11, 12, 13, 99}, {14, 15, 16, 99}, {17, 18, 19, 99}, {99, 99, 99, 99}, {99, 99, 99, 99}},
        {{21, 22, 23, 99}, {24, 25, 26, 99}, {27, 28, 29, 99}, {99, 99, 99, 99}, {99, 99, 99, 99}}
    };
const size_t RGBA_INPUT_FRAME_LONGER_STRIDE_SIZE = 2 * 5 * 4;
const int RGBA_INPUT_FRAME_LONGER_STRIDE_PITCH = 5;

float FLOAT_OUTPUT_FRAME_REF[2][3][3] =
    {
        {{11, 12, 13}, {14, 15, 16},
         {17, 18, 19}},
        {{21, 22, 23}, {24, 25, 26},
         {27, 28, 29}}
    };
const size_t FLOAT01_OUTPUT_FRAME_REF_SIZE = 2 * 3 * 3;

float FLOAT_OUTPUT_FRAME_COMBINED_REF[2][2][3][3] = {
    {
        {{111, 112, 113}, {114, 115, 116}, {117, 118, 119}},
        {{121, 122, 123}, {124, 125, 126}, {127, 128, 129}}
    },
    {
        {{11, 12, 13}, {14, 15, 16}, {17, 18, 19}},
        {{21, 22, 23}, {24, 25, 26}, {27, 28, 29}}
    }
};

const size_t FLOAT_OUTPUT_FRAMES_COMBINED_REF_SIZE = 2 * 2 * 3 * 3;

template<typename T>
struct Buffer {
  T *cpu_data_ptr;
  size_t buff_len;
  size_t pitch;
  PixelType pixel_type;

  [[nodiscard]] size_t len_bytes() const {
    return buff_len * sizeof(T);
  }
};

struct TestData {
  std::vector<Buffer<uint8_t>> inputs;
  Buffer<float> output;
};

struct TestInputBuffers {
  std::vector<std::unique_ptr<CUDABuffer>> cuda_buffers;
  std::vector<frames::buffer::Description> buffer_descriptions;
};

const Buffer<float> SINGLE_BUFFER_EXPECTED_OUTPUT = {
    (float *) (FLOAT_OUTPUT_FRAME_REF),
    FLOAT01_OUTPUT_FRAME_REF_SIZE,
    static_cast<size_t>(TEST_RESOLUTION.width),
    PixelType::FP_32_RGB_NORMALIZED
};

const Buffer<float> COMBINED_BUFFER_EXPECTED_OUTPUT = {
    (float *) (FLOAT_OUTPUT_FRAME_COMBINED_REF),
    FLOAT_OUTPUT_FRAMES_COMBINED_REF_SIZE,
    static_cast<size_t>(TEST_RESOLUTION.width),
    PixelType::FP_32_RGB_NORMALIZED
};

class TransformRGB : public testing::TestWithParam<TestData> {

};

TestInputBuffers create_input_buffer_descriptions(const std::vector<Buffer<uint8_t>>& inputs) {
  TestInputBuffers test_input_buffers{};
  auto& cuda_buffers = test_input_buffers.cuda_buffers;
  auto& input_frame_descriptions = test_input_buffers.buffer_descriptions;

  for (const auto& input_buffer :inputs) {
    cuda_buffers.emplace_back(
        std::make_unique<CUDABuffer>(input_buffer.len_bytes())
    );
    auto &cuda_buffer = *cuda_buffers.back();
    cuda_buffer.fill(input_buffer.cpu_data_ptr, input_buffer.len_bytes());

    input_frame_descriptions.emplace_back(frames::buffer::Description{
        cuda_buffer.data_ptr(),
        TEST_RESOLUTION,
        MemoryType::GPU,
        input_buffer.pixel_type,
        Layout::NHWC,
        input_buffer.pitch
    });
  }

  return test_input_buffers;
}

TEST_P(TransformRGB, RGB_FLOAT_01_CONVERSION) {
  //Given
  auto test_data = GetParam();
  const auto &input_buffers = test_data.inputs;
  const auto &output_buffer = test_data.output;

  auto test_input_buffers = create_input_buffer_descriptions(input_buffers);
  auto output_gpu_buffer = RGBFloat0to1NHWCFramesGPUCompactedBuffer(input_buffers.size(), TEST_RESOLUTION);

  //When
  output_gpu_buffer.fill_from_gpu_frames(test_input_buffers.buffer_descriptions);

  //Then
  float output_cpu_buff[output_buffer.buff_len];
  const auto reference_buffer = output_buffer.cpu_data_ptr;
  auto output_memcpy_error = cudaMemcpy(&output_cpu_buff,
                                        output_gpu_buffer.get_buffer_ptr(),
                                        output_buffer.len_bytes(),
                                        cudaMemcpyDeviceToHost);
  ASSERT_EQ(output_memcpy_error, cudaSuccess);

  for (auto i = 0; i < output_buffer.buff_len; i++) {
    EXPECT_EQ(output_cpu_buff[i], reference_buffer[i] / 255.0f);
  }
}

TEST_P(TransformRGB, RGB_FLOAT_0255_CONVERSION) {
  //Given
  auto test_data = GetParam();
  const auto &input_buffers = test_data.inputs;
  const auto &output_buffer = test_data.output;

  auto test_input_buffers = create_input_buffer_descriptions(input_buffers);
  auto output_gpu_buffer = RGBFloat0to255NHWCFramesGPUCompactedBuffer(input_buffers.size(), TEST_RESOLUTION);

  //When
  output_gpu_buffer.fill_from_gpu_frames(test_input_buffers.buffer_descriptions);

  //Then
  float output_cpu_buff[output_buffer.buff_len];
  const auto reference_buffer = output_buffer.cpu_data_ptr;
  auto output_memcpy_error = cudaMemcpy(&output_cpu_buff,
                                        output_gpu_buffer.get_buffer_ptr(),
                                        output_buffer.len_bytes(),
                                        cudaMemcpyDeviceToHost);
  ASSERT_EQ(output_memcpy_error, cudaSuccess);

  for (auto i = 0; i < output_buffer.buff_len; i++) {
    EXPECT_EQ(output_cpu_buff[i], reference_buffer[i]);
  }
}

INSTANTIATE_TEST_SUITE_P(TransformTests,
                         TransformRGB,
                         testing::Values(
                             TestData{
                                 {Buffer<uint8_t>{
                                     (uint8_t *) (&RGB_INPUT_FRAME),
                                     RGB_INPUT_FRAME_SIZE,
                                     SHORT_INPUT_FRAME_PITCH * sizeof(uint8_t) * RGB_CHANNELS_NUM,
                                     PixelType::UINT8_RGB
                                 }},
                                 SINGLE_BUFFER_EXPECTED_OUTPUT
                             },
                             TestData{
                                 {Buffer<uint8_t>{
                                     (uint8_t *) (&RGBA_INPUT_FRAME),
                                     RGBA_INPUT_FRAME_SIZE,
                                     SHORT_INPUT_FRAME_PITCH * sizeof(uint8_t) * RGBA_CHANNELS_NUM,
                                     PixelType::UINT8_RGBA
                                 }},
                                 SINGLE_BUFFER_EXPECTED_OUTPUT
                             },
                             TestData{
                                 {Buffer<uint8_t>{
                                     (uint8_t *) (&RGB_INPUT_FRAME_LONGER_STRIDE),
                                     RGB_INPUT_FRAME_LONGER_STRIDE_SIZE,
                                     RGB_INPUT_FRAME_LONGER_STRIDE_PITCH  * sizeof(uint8_t) * RGB_CHANNELS_NUM,
                                     PixelType::UINT8_RGB
                                 }},
                                 SINGLE_BUFFER_EXPECTED_OUTPUT
                             },
                             TestData{
                                 {Buffer<uint8_t>{
                                     (uint8_t *) (&RGBA_INPUT_FRAME_LONGER_STRIDE),
                                     RGBA_INPUT_FRAME_LONGER_STRIDE_SIZE,
                                     RGBA_INPUT_FRAME_LONGER_STRIDE_PITCH * sizeof(uint8_t) * RGBA_CHANNELS_NUM,
                                     PixelType::UINT8_RGBA
                                 }},
                                 SINGLE_BUFFER_EXPECTED_OUTPUT
                             },
                             TestData{
                                 {Buffer<uint8_t>{
                                     (uint8_t *) (&RGB_INPUT_FRAME_2),
                                     RGB_INPUT_FRAME_SIZE,
                                     SHORT_INPUT_FRAME_PITCH * sizeof(uint8_t) * RGB_CHANNELS_NUM,
                                     PixelType::UINT8_RGB
                                 },
                                  Buffer<uint8_t>{
                                      (uint8_t *) (&RGB_INPUT_FRAME),
                                      RGB_INPUT_FRAME_SIZE,
                                      SHORT_INPUT_FRAME_PITCH * sizeof(uint8_t) * RGB_CHANNELS_NUM,
                                      PixelType::UINT8_RGB
                                  }},
                                 COMBINED_BUFFER_EXPECTED_OUTPUT
                             },
                             TestData{
                                 {Buffer<uint8_t>{
                                     (uint8_t *) (&RGB_INPUT_FRAME_2),
                                     RGB_INPUT_FRAME_SIZE,
                                     SHORT_INPUT_FRAME_PITCH * sizeof(uint8_t) * RGB_CHANNELS_NUM,
                                     PixelType::UINT8_RGB
                                 },
                                  Buffer<uint8_t>{
                                      (uint8_t *) (&RGBA_INPUT_FRAME),
                                      RGBA_INPUT_FRAME_SIZE,
                                      SHORT_INPUT_FRAME_PITCH * sizeof(uint8_t) * RGBA_CHANNELS_NUM,
                                      PixelType::UINT8_RGBA
                                  }},
                                 COMBINED_BUFFER_EXPECTED_OUTPUT
                             },
                             TestData{
                                 {Buffer<uint8_t>{
                                     (uint8_t *) (&RGB_INPUT_FRAME_2),
                                     RGB_INPUT_FRAME_SIZE,
                                     SHORT_INPUT_FRAME_PITCH * sizeof(uint8_t) * RGB_CHANNELS_NUM,
                                     PixelType::UINT8_RGB
                                 },
                                  Buffer<uint8_t>{
                                      (uint8_t *) (&RGB_INPUT_FRAME_LONGER_STRIDE),
                                      RGB_INPUT_FRAME_LONGER_STRIDE_SIZE,
                                      RGB_INPUT_FRAME_LONGER_STRIDE_PITCH * sizeof(uint8_t) * RGB_CHANNELS_NUM,
                                      PixelType::UINT8_RGB
                                  }},
                                 COMBINED_BUFFER_EXPECTED_OUTPUT
                             }
                         ));

}
