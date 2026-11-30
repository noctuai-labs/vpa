#pragma once
#include <cstdlib>
#include "nct_core/exceptions.hpp"

namespace nct {

class IGPUBuffer {
 public:
  virtual ~IGPUBuffer() = default;

  /**
   * @return Memory address of the buffer's first element (the pointer is valid in device's address space).
   */
  [[nodiscard]] virtual void* data_ptr() const = 0;

  /**
   * @return Buffer size in bytes.
   */
  [[nodiscard]] virtual size_t size() const = 0;

  /**
   * Fills the GPU buffer with data from host
   * @param cpu_src Data to be copied beginning
   * @param num_bytes The amount of data to be copied (in bytes)
   */
  virtual void fill(void* cpu_src, size_t num_bytes) = 0;

  /**
   * Fills the GPU buffer with the data from host.
   * It tries to fill entire GPU buffer capacity.
   * Caller must ensure the CPU buffer is long enough.
   * @param cpu_src
   */
  virtual void fill(void* cpu_src) = 0;

  /**
   * Fills the device buffer with `0x00` bytes.
   */
  virtual void clear() = 0;

  /**
   * Copy the data from the device to host memory.
   * @param cpu_src Destination location of the data (in host address space)
   * @param num_bytes The amount of data to be copied (in bytes)
   */
  virtual void read(void* cpu_dst, size_t num_bytes) = 0;
};

class GPUBufferAllocationError : public NoctuaiError {
 public:
  explicit GPUBufferAllocationError(std::string&& details ="") : NoctuaiError(std::move(details)) {}
};

class GPUBufferCopyingError : public NoctuaiError {
 public:
  explicit GPUBufferCopyingError(std::string&& details ="") : NoctuaiError(std::move(details)) {}
};

class GPUBufferClearError : public NoctuaiError {
 public:
  explicit GPUBufferClearError(std::string&& details ="") : NoctuaiError(std::move(details)) {}
};

}