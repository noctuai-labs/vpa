#pragma once
#include "cuda_runtime.h"
#include <nct_core/exceptions.hpp>

namespace nct {

//
// TODO: Make this struct GPUParams
struct GPUParams {
  int gpu_id;
};

// this would only be available if we would use the platform with CUDA support.
struct CUDAParams {

};

class CUDAParameters {
 public:
  const int gpu_id;
  cudaStream_t cuda_stream{};

  explicit CUDAParameters();
  /**
   *
   * @param gpu_id
   */
  explicit CUDAParameters(int gpu_id);

  virtual ~CUDAParameters();
};

class CUDAStreamCreateError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};
}