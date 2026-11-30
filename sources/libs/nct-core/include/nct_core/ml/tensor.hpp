#pragma once
#include <nct_core/exceptions.hpp>
#include <cuda_runtime.h>
#include <fstream>
#include <sstream>

#include <nct_core/log.hpp>
#include <iostream>
#include <cstring>

namespace nct::ml {

constexpr std::string_view TENSOR_LOG_TAG = "Tensor";

class TensorLoadingError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class TensorAllocationError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class ITensor {
 public:
  ~ITensor() = default;

  virtual void *gpu_ptr() const = 0;
};

template <typename T>
class ATensor : public ITensor {
 public:
  explicit ATensor(size_t num_elements) : size_bytes(num_elements * sizeof(T)), num_elements(num_elements) {
    allocate_gpu_buffer();
    allocate_cpu_buffer();
  }

  explicit ATensor(size_t num_elements, T *cpu_buffer_, T *gpu_buffer_)
      : size_bytes(num_elements * sizeof(T)),
        num_elements(num_elements),
        gpu_buffer(gpu_buffer_),
        cpu_buffer(cpu_buffer_) {}

  virtual ~ATensor() {
    if (owns_gpu_buffer) free_gpu_buffer();
    if (owns_cpu_buffer) free_cpu_buffer();
  }

  [[nodiscard]] void *gpu_ptr() const override { return gpu_buffer; }

  [[nodiscard]] T *cpu_ptr() const { return cpu_buffer; }

  void clear() { memset(cpu_buffer, 0, size_bytes); }

  void set_cpu(const T *data) { memcpy(cpu_buffer, data, size_bytes); }

  void bind_gpu(void *gpu_ptr) {
    if (owns_gpu_buffer) {
      free_gpu_buffer();
    }
    gpu_buffer = static_cast<T *>(gpu_ptr);
    owns_gpu_buffer = false;
  }

  void to_cpu() { cudaMemcpy(cpu_buffer, gpu_buffer, size_bytes, cudaMemcpyDeviceToHost); }

  void to_gpu() { cudaMemcpy(gpu_buffer, cpu_buffer, size_bytes, cudaMemcpyHostToDevice); }

  void dump(const std::string &path) {
    std::ofstream file(path, std::ios::binary);
    file.write(reinterpret_cast<char *>(cpu_buffer), size_bytes);
  }

  void load(const std::string &path) {
    std::ifstream file_stream(path, std::ios::binary);

    if (file_stream.is_open()) {
      file_stream.read((char *)cpu_buffer, size_bytes);
      Log::debug(TENSOR_LOG_TAG, "Loaded " + std::to_string(size_bytes) + " bytes from " + path + " into tensor.");
    } else {
      Log::error(TENSOR_LOG_TAG, std::string("Cannot load tensor from binary file. Reason: ") + strerror(errno));
      throw TensorLoadingError(std::string("Could not open binary file. Reason: ") + strerror(errno));
    }
  }

  bool content_equals(const ATensor &rhs) const {
    if (num_elements != rhs.num_elements) return false;
    for (auto i = 0; i < num_elements; i++) {
      auto &v1 = cpu_buffer[i];
      auto &v2 = rhs.cpu_buffer[i];
      if (v1 != v2) {
        return false;
      }
    }
    return true;
  }

  static bool is_content_similar(const ATensor &lhs, const ATensor &rhs, const T tolerance) {
    if (lhs.num_elements != rhs.num_elements) return false;

    for (auto i = 0; i < lhs.num_elements; i++) {
      auto &v1 = lhs.cpu_buffer[i];
      auto &v2 = rhs.cpu_buffer[i];

      if (std::abs(v1 - v2) > tolerance) {
        return false;
      }
    }
    return true;
  }

  static T get_max_diff(const ATensor &lhs, const ATensor &rhs) {
    if (lhs.num_elements != rhs.num_elements) throw InvalidArgument();

    T max_diff = 0;

    for (auto i = 0; i < lhs.num_elements; i++) {
      auto &v1 = lhs.cpu_buffer[i];
      auto &v2 = rhs.cpu_buffer[i];

      if (std::abs(v1 - v2) > max_diff) {
        max_diff = std::abs(v1 - v2);
      }
    }
    return max_diff;
  }

  const size_t size_bytes;
  const size_t num_elements;

 protected:
  T *gpu_buffer = nullptr;
  T *cpu_buffer = nullptr;
  bool owns_gpu_buffer = false;
  bool owns_cpu_buffer = false;

  void allocate_cpu_buffer() {
    cpu_buffer = static_cast<T *>(malloc(size_bytes));
    if (nullptr == cpu_buffer) {
      throw TensorAllocationError("Could not allocate CPU buffer for tensor of size: " + std::to_string(size_bytes));
    }
    Log::debug(TENSOR_LOG_TAG, "Allocated: " + std::to_string(size_bytes) + " bytes on CPU.");

    owns_cpu_buffer = true;
  }

  void free_cpu_buffer() {
    free(cpu_buffer);
    cpu_buffer = nullptr;
  }

  void allocate_gpu_buffer() {
    auto malloc_error = cudaMalloc(&gpu_buffer, size_bytes);

    if (malloc_error != cudaSuccess) {
      throw TensorAllocationError("Could not allocate GPU Cuda buffer for tensor of size: " +
                                  std::to_string(size_bytes));
    }
    Log::debug(TENSOR_LOG_TAG, "Allocated: " + std::to_string(size_bytes) + " bytes on GPU.");

    owns_gpu_buffer = true;
  }

  void free_gpu_buffer() {
    cudaFree(gpu_buffer);
    gpu_buffer = nullptr;
  }
};

template <typename T>
class Tensor1D : public ATensor<T> {
 public:
  explicit Tensor1D(int d0) : ATensor<T>(d0), d0(d0) {}

  explicit Tensor1D(int d0, T *cpu_buffer, T *gpu_buffer) : ATensor<T>(d0, cpu_buffer, gpu_buffer), d0(d0) {}

  T &operator[](int idx0) { return this->cpu_buffer[idx0]; }

  const T &operator[](int idx0) const { return this->cpu_buffer[idx0]; }

  [[nodiscard]] std::array<int, 1> shape() const noexcept { return {d0}; }

  bool operator==(const Tensor1D &rhs) const { return d0 == rhs.d0 && this->content_equals(rhs); }

  bool operator!=(const Tensor1D &rhs) const { return rhs != *this; }

  [[nodiscard]] std::string to_string() const {
    std::stringstream ss;

    ss << '[';
    for (auto i = 0; i < d0 - 1; i++) {
      ss << (*this)[i] << ",";
    }
    ss << (*this)[d0 - 1] << ']';

    return ss.str();
  }

 private:
  int d0;
};

template <typename T>
class Tensor2D : public ATensor<T> {
 public:
  explicit Tensor2D(int d0, int d1) : ATensor<T>(d0 * d1), d0(d0), d1(d1) {}

  explicit Tensor2D(int d0, int d1, T *cpu_buffer, T *gpu_buffer)
      : ATensor<T>(d0 * d1, cpu_buffer, gpu_buffer), d0(d0), d1(d1) {}

  [[nodiscard]] Tensor1D<T> operator[](int idx) {
    auto offset = d1 * idx;
    return Tensor1D<T>(d1, this->cpu_buffer + offset, this->gpu_buffer + offset);
  }

  [[nodiscard]] Tensor1D<T> operator[](int idx) const {
    auto offset = d1 * idx;
    return Tensor1D<T>(d1, this->cpu_buffer + offset, this->gpu_buffer + offset);
  }

  [[nodiscard]] std::array<int, 2> shape() const noexcept { return {d0, d1}; }

  bool operator==(const Tensor2D &rhs) const { return d0 == rhs.d0 && d1 == rhs.d1 && this->content_equals(rhs); }

  bool operator!=(const Tensor2D &rhs) const { return rhs != *this; }

  [[nodiscard]] std::string to_string() const {
    std::stringstream ss;

    ss << '[';
    for (int i = 0; i < d0 - 1; i++) {
      ss << (*this)[i].to_string() << ",\n";
    }
    ss << (*this)[d0 - 1].to_string() << ']';

    return ss.str();
  }

 private:
  int d0, d1;
};

template <typename T>
class Tensor3D : public ATensor<T> {
 public:
  explicit Tensor3D(int d0, int d1, int d2) : ATensor<T>(d0 * d1 * d2), d0(d0), d1(d1), d2(d2) {}

  explicit Tensor3D(int d0, int d1, int d2, T *cpu_buffer, T *gpu_buffer)
      : ATensor<T>(d0 * d1 * d2, cpu_buffer, gpu_buffer), d0(d0), d1(d1), d2(d2) {}

  [[nodiscard]] Tensor2D<T> operator[](int idx) {
    auto offset = d1 * d2 * idx;
    return Tensor2D<T>(d1, d2, this->cpu_buffer + offset, this->gpu_buffer + offset);
  }

  [[nodiscard]] Tensor2D<T> operator[](int idx) const {
    auto offset = d1 * d2 * idx;
    return Tensor2D<T>(d1, d2, this->cpu_buffer + offset, this->gpu_buffer + offset);
  }

  [[nodiscard]] std::array<int, 3> shape() const noexcept { return {d0, d1, d2}; }

  bool operator==(const Tensor3D &rhs) const {
    return d0 == rhs.d0 && d1 == rhs.d1 && d2 == rhs.d2 && this->content_equals(rhs);
  }

  bool operator!=(const Tensor3D &rhs) const { return rhs != *this; }

 private:
  int d0, d1, d2;
};

template <typename T>
class Tensor4D : public ATensor<T> {
 public:
  explicit Tensor4D(int d0, int d1, int d2, int d3) : ATensor<T>(d0 * d1 * d2 * d3), d0(d0), d1(d1), d2(d2), d3(d3) {}

  explicit Tensor4D(int d0, int d1, int d2, int d3, T *cpu_buffer, T *gpu_buffer)
      : ATensor<T>(d0 * d1 * d2 * d3, cpu_buffer, gpu_buffer), d0(d0), d1(d1), d2(d2), d3(d3) {}

  [[nodiscard]] Tensor3D<T> operator[](int idx) {
    auto offset = d1 * d2 * d3 * idx;
    return Tensor3D<T>(d1, d2, d3, this->cpu_buffer + offset, this->gpu_buffer + offset);
  }

  [[nodiscard]] Tensor3D<T> operator[](int idx) const {
    auto offset = d1 * d2 * d3 * idx;
    return Tensor3D<T>(d1, d2, d3, this->cpu_buffer + offset, this->gpu_buffer + offset);
  }

  [[nodiscard]] std::array<int, 4> shape() const noexcept { return {d0, d1, d2, d3}; }

  bool operator==(const Tensor4D &rhs) const {
    return d0 == rhs.d0 && d1 == rhs.d1 && d2 == rhs.d2 && d3 == rhs.d3 && this->content_equals(rhs);
  }

  bool operator!=(const Tensor4D &rhs) const { return rhs != *this; }

 private:
  int d0, d1, d2, d3;
};
}
