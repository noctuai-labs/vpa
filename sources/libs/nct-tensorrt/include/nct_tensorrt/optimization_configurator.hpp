#pragma once
#include <vector>
#include <NvInfer.h>
#include <nct_settings/analytics/model.hpp>

namespace nct::ml::tensorrt {

using ModelInputsDimensions = std::vector<nvinfer1::Dims>;
using OptimizationProfiles = std::vector<nvinfer1::IOptimizationProfile *>;

class DynamicShapeConfigurator {
 public:
  explicit DynamicShapeConfigurator(const settings::Model &model_settings);

  [[nodiscard]] OptimizationProfiles get(nvinfer1::IBuilder &builder) const;
  [[nodiscard]] ModelInputsDimensions get_input_dimensions(int batch_size) const;
 private:
  settings::Model model_settings_;
  nvinfer1::Dims single_batch_dimensions_;

  [[nodiscard]] nvinfer1::Dims create_shape_for_batch_size(int batch_size) const;
};

}