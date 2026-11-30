#include "nct_core/utils/gpu_parameters.hpp"
#include <nct_core/log.hpp>
#include <fmt/format.h>

namespace nct {

CUDAParameters::CUDAParameters(int gpu_id) :
    gpu_id(gpu_id) {
  auto stream_create_status = cudaStreamCreate(&cuda_stream);

  if (stream_create_status != cudaSuccess) {
    auto msg = fmt::format("Cannot create cuda stream, error: {}", stream_create_status);
    throw CUDAStreamCreateError(msg);
  }

}

CUDAParameters::~CUDAParameters() {
  if (cuda_stream) {
    cudaStreamDestroy(cuda_stream);
    cuda_stream = nullptr;
  }
}

CUDAParameters::CUDAParameters(): gpu_id(-1), cuda_stream(nullptr) {

}
}