#pragma once
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/ml/tasks/appearance_anomaly.hpp>
#include <nct_settings/analytics/model.hpp>

#include <nct_tensorrt/model_instance_factory.hpp>

namespace nct::ml {
class AppearanceAnomalyModelRunnerFactory : private tensorrt::ModelInstanceFactory {
 public:
  [[nodiscard]] static std::unique_ptr<AAppearanceAnomalyModelRunner> create(CUDAParameters &cuda_parameters);
};
}
