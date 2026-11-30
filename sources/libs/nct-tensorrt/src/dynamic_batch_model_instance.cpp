#include "nct_tensorrt/dynamic_batch_model_instance.hpp"

#include <NvOnnxParser.h>
#include <NvInfer.h>

#include "logger.h"
#include <nct_core/utils/filesystem.hpp>

#include <nct_core/log.hpp>
#include <fmt/format.h>

namespace nct::ml::tensorrt {

constexpr std::string_view LOG_TAG = "TRT_DYN";
constexpr size_t MAX_WORKSPACE_SIZE = 1 << 30;

DynamicBatchModelInstance::DynamicBatchModelInstance(const settings::Model &model_settings,
                                                     const CUDAParameters &cuda_parameters)
    : IModelInstance(model_settings), profile_selector_(model_settings.optimization_profiles) {
  auto n_profiles = model_settings.optimization_profiles.size();
  Log::info(LOG_TAG, fmt::format("Creating model instance [{}] with {} profile(s)", model_settings.name, n_profiles));

  for (auto i = 0; i < n_profiles; i++) {
    engines_.emplace_back(model_settings, cuda_parameters, i);
  }
}

void DynamicBatchModelInstance::run(IModelIOBuffers &io_buffers, int batch_size) {
  if (batch_size == 0) {
    Log::debug(LOG_TAG, "Skipping inference on batch size = 0");
    return;
  }
  auto profile_idx = profile_selector_.get_profile_idx(batch_size);
  auto &engine = engines_.at(profile_idx);
  Log::debug(LOG_TAG, fmt::format("Selected {} profile of {} model", profile_idx, model_settings.name));
  engine.run(io_buffers, batch_size);
}

}