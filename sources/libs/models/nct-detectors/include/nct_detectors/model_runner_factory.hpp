#pragma once
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/utils/env.hpp>
#include <nct_core/ml/tasks/detector.hpp>
#include <nct_settings/analytics/model.hpp>
#include <nct_tensorrt/model_instance_factory.hpp>

namespace nct::ml {

const std::string INTRUDER_DETECTION_SAHI_ENABLED = EnvProvider::get("VPA_SAHI_ENABLED", "True");

bool is_sahi_enabled(const std::string &env_var);

enum class DetectorRunnerBackend { YOLOX, YOLOV5, SAHI };

class DetectorModelRunnerFactory : private tensorrt::ModelInstanceFactory {
 public:
  static std::unique_ptr<ADetectorModelRunner> create(CUDAParameters &cuda_parameters,
                                                      const std::string &detector_version);

  static std::unique_ptr<IModelInstance> create_model_instance(CUDAParameters &cuda_parameters,
                                                               const std::string &detector_version);
};
}