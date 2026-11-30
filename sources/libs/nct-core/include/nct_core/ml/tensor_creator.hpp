#pragma once
#include <nct_settings/analytics/model.hpp>
#include "tensor.hpp"

#include <string>
#include <algorithm>

namespace nct::ml {

template<typename T>
class TensorCreator {
 public:
  static Tensor1D<T> create_1d(const std::string &name, const settings::Model &model_settings) {
    auto shape = read_tensor_shape(name, model_settings);

    return Tensor1D<T>(shape[0]);
  }

  static Tensor2D<T> create_2d(const std::string &name, const settings::Model &model_settings) {
    auto shape = read_tensor_shape(name, model_settings);

    return Tensor2D<T>(shape[0], shape[1]);
  }

  static Tensor3D<T> create_3d(const std::string &name, const settings::Model &model_settings) {
    auto shape = read_tensor_shape(name, model_settings);

    return Tensor3D<T>(shape[0], shape[1], shape[2]);
  }

  static Tensor4D<T> create_4d(const std::string &name, const settings::Model &model_settings) {
    auto shape = read_tensor_shape(name, model_settings);

    return Tensor4D<T>(shape[0], shape[1], shape[2], shape[3]);
  }
 private:
  static settings::TensorShape read_tensor_shape(const std::string &name, const settings::Model &model_settings) {
    const auto &stored_shape = model_settings.tensor_shapes.at(name);

    auto max_batch_size = model_settings.get_max_batch_size();

    settings::TensorShape shape;
    std::transform(
        stored_shape.begin(),
        stored_shape.end(),
        std::back_inserter(shape),
        [max_batch_size](auto dim_shape) {
          if (dim_shape == -1) return max_batch_size;
          return dim_shape;
        }
    );

    return shape;
  }

};
}