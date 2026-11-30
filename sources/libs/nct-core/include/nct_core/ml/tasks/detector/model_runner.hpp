#pragma once
#include "settings.hpp"
#include <nct_core/frames/frames.hpp>
#include <nct_core/ml/common/detected_object.hpp>
#include <nct_core/ml/model_instance.hpp>
#include <nct_core/ml/model_runner.hpp>
#include <nct_core/log.hpp>

#include <fmt/format.h>

namespace nct::ml {

class ADetectorModelRunner : public AModelRunner {
 public:
  explicit ADetectorModelRunner(std::unique_ptr<IModelInstance> &&model_instance)
      : AModelRunner(), model_instance_(std::move(model_instance)) {}

  virtual std::vector<DetectedObjects> detect_objects(frames::IBatchedFrames &batched_frames,
                                                      const std::vector<DetectorSettingsValues> &settings) = 0;

  Resolution get_model_resolution() const { return model_instance_->model_settings.resolution; }

  int get_model_max_batch_size() const {
    const auto &model_optimization_profiles = model_instance_->model_settings.optimization_profiles;

    if (model_optimization_profiles.size() == 1) {
      return model_optimization_profiles[0].max_batch_size;
    }
    // in case when number of optimization profiles is different than one we should handle it separately because then we
    // use DynamicBatchModelInstance and max batch size is dynamic
    // TODO: handle this case if any detector model configuration file "optimization_profiles" different than one
    else {
      const std::string error_message{
          fmt::format("Cannot get max batch size. Number of optimization profiles found in {} is different than 1",
                      model_instance_->model_settings.path)};
      Log::error(error_message);
      throw NoctuaiError(error_message);
    }
  }

 protected:
  std::unique_ptr<IModelInstance> model_instance_;
};
}