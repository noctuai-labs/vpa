#include "nct_core/gpu/cuda_buffer.hpp"
#include "cuda_runtime.h"
#include <spdlog/spdlog.h>
namespace nct {

CUDABuffer::CUDABuffer(size_t size): buffer_len(size) {
  auto malloc_status = cudaMalloc(&data, size);

  if (malloc_status != cudaSuccess) {
    spdlog::error("Cuda allocation error: {}", malloc_status);
    throw GPUBufferAllocationError("Could not allocate CUDA buffer");
  }
}

CUDABuffer::~CUDABuffer() {
  if (data != nullptr) {
    cudaFree(data);
    data = nullptr;
  }
}

void *CUDABuffer::data_ptr() const {
  return data;
}

size_t CUDABuffer::size() const {
  return buffer_len;
}

void CUDABuffer::fill(void *cpu_src, size_t num_bytes) {
  if (num_bytes > buffer_len) {
    throw GPUBufferCopyingError("Could not copy more data than buffer capacity");
  }

  auto memcpy_status = cudaMemcpy(
        data,
        cpu_src,
        num_bytes,
        cudaMemcpyHostToDevice
      );

  if (memcpy_status != cudaSuccess) {
    spdlog::error("Cuda memcpy failed, error code: {}", memcpy_status);
    throw GPUBufferCopyingError("CUDA copy failed");
  }
}
void CUDABuffer::clear() {
  auto error_code = cudaMemset(data, 0, buffer_len);

  if (error_code != cudaSuccess) {
    spdlog::info("Could not reset buffer, error_code: {}", error_code);
    throw GPUBufferClearError("Could not clear buffer");
  }
}

void CUDABuffer::read(void *cpu_dst, size_t num_bytes) {
  if (num_bytes > buffer_len) {
    throw GPUBufferCopyingError("Could not read more data than buffer capacity");
  }

  auto memcpy_status = cudaMemcpy(
      cpu_dst,
      data,
      num_bytes,
      cudaMemcpyDeviceToHost
  );

  if (memcpy_status != cudaSuccess) {
    spdlog::error("Cuda memcpy failed, error code: {}", memcpy_status);
    throw GPUBufferCopyingError("CUDA copy failed");
  }
}

void CUDABuffer::fill(void *cpu_src) {
  fill(cpu_src, buffer_len);
}

}
