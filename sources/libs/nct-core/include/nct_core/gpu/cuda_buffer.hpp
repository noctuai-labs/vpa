#pragma once
#include "buffer.hpp"

namespace nct {

class CUDABuffer : public IGPUBuffer {
 public:
  explicit CUDABuffer(size_t size);
  ~CUDABuffer() override;


  [[nodiscard]] void* data_ptr() const override;
  [[nodiscard]] size_t size() const override;
  void fill(void* cpu_src, size_t num_bytes) override;
  void fill(void* cpu_src) override;
  void clear() override;
  void read(void* cpu_dst, size_t num_bytes) override;
 private:
  void* data = nullptr;
  size_t buffer_len;
};
}