#include "nct_tensorrt/optimization_configurator.hpp"
#include <algorithm>
#include <fmt/format.h>
#include <nct_core/log.hpp>

namespace nct::ml::tensorrt {
constexpr std::string_view LOG_TAG = "TRT_OPTIMIZER";

nvinfer1::Dims create_nvinfer_dims(const std::vector<int> &shape) {
  const auto n_dims = shape.size();
  if (n_dims > nvinfer1::Dims::MAX_DIMS) {
    throw InvalidArgument(fmt::format("Default dynamic shape does not support: {} dimensional input tensors.",
                                      n_dims));
  }

  auto dims = nvinfer1::Dims();
  for (auto i = 0; i < n_dims; i++) {
    dims.d[i] = shape[i];
  }
  dims.nbDims = n_dims;
  return dims;
}

DynamicShapeConfigurator::DynamicShapeConfigurator(const settings::Model &model_settings) :
    model_settings_(model_settings) {
  if (model_settings.optimization_profiles.empty()) {
    throw InvalidArgument("Cannot create DynamicShapeConfigurator if model instance has no batch sizes specified.");
  }

  auto &input_shape = model_settings_.input_shape;
  single_batch_dimensions_ = create_nvinfer_dims(input_shape);
}

OptimizationProfiles DynamicShapeConfigurator::get(nvinfer1::IBuilder &builder) const {
  Log::info(LOG_TAG, fmt::format("Creating Optimization Profiles for model: {}", model_settings_.name));
  OptimizationProfiles profiles;

  for (const auto &profile_config : model_settings_.optimization_profiles) {
    Log::debug(LOG_TAG,
               fmt::format("Creating optimization profile for model: {} [min: {}, opt: {}, max: {}]",
                           model_settings_.name,
                           profile_config.min_batch_size,
                           profile_config.opt_batch_size,
                           profile_config.max_batch_size));

    auto profile = builder.createOptimizationProfile();

    using nvinfer1::OptProfileSelector;
    profile->setDimensions(model_settings_.input_tensor_name.c_str(),
                           OptProfileSelector::kMIN,
                           create_shape_for_batch_size(profile_config.min_batch_size));

    profile->setDimensions(model_settings_.input_tensor_name.c_str(),
                           OptProfileSelector::kOPT,
                           create_shape_for_batch_size(profile_config.opt_batch_size));

    profile->setDimensions(model_settings_.input_tensor_name.c_str(),
                           OptProfileSelector::kMAX,
                           create_shape_for_batch_size(profile_config.max_batch_size));

    profiles.push_back(profile);
  }

  return profiles;
}

ModelInputsDimensions DynamicShapeConfigurator::get_input_dimensions(int batch_size) const {
  return {create_shape_for_batch_size(batch_size)};
}

nvinfer1::Dims DynamicShapeConfigurator::create_shape_for_batch_size(int batch_size) const {
  auto batch_dimensions = single_batch_dimensions_;
  batch_dimensions.d[0] = batch_size;

  return batch_dimensions;
}

}

