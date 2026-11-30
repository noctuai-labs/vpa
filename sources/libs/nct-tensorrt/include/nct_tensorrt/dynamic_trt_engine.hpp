#pragma once
#include <memory>
#include <nct_core/ml/model_instance.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_settings/analytics/model.hpp>
#include <NvInfer.h>
#include <NvInferRuntime.h>
#include <vector>
#include <string>
#include "optimization_configurator.hpp"

namespace nct::ml::tensorrt {

class DynamicTRTEngine {
 public:
  explicit DynamicTRTEngine(const settings::Model& model_settings, const CUDAParameters& cuda_parameters, int profile_idx);

  void run(IModelIOBuffers &io_buffers, int batch_size);
 private:
  const CUDAParameters& cuda_parameters_;

  std::unique_ptr<nvinfer1::ICudaEngine> engine_;
  std::unique_ptr<nvinfer1::IRuntime> runtime_;
  std::unique_ptr<nvinfer1::IExecutionContext> context_;
  std::unique_ptr<nvinfer1::IHostMemory> serialized_engine_;
  DynamicShapeConfigurator optimization_configurator_;

  void load_engine();
  void save_engine();

  std::string onnx_path_;
  std::string cached_engine_path_;
  std::string cached_settings_path_;
  settings::Model settings_;
  int profile_idx_;

  void log_io_tensor_summary() const;
  [[nodiscard]] bool is_cached_engine_compatible();
  void build_from_onnx();
  void set_input_dimensions(int batch_size);

  static constexpr std::string_view ENGINE_CACHE_DIR = "/etc/noctuai/engine_cache";
};

class TRTInitializationError : public ModelLoadingError {
  using ModelLoadingError::ModelLoadingError;
};

}
