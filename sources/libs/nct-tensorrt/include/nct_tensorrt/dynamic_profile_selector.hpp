#pragma once

#include <nct_settings/analytics/model.hpp>
#include <nct_core/exceptions.hpp>
#include <vector>

namespace nct::ml::tensorrt {

class DynamicProfileSelector {
 public:
  explicit DynamicProfileSelector(const std::vector<settings::OptimizationProfile> &optimization_profiles) :
      optimization_profiles_(optimization_profiles) {

  }

  [[nodiscard]] uint32_t get_profile_idx(int batch_size) {
    auto iter = std::find_if(
        optimization_profiles_.begin(),
        optimization_profiles_.end(),
        [&batch_size](const settings::OptimizationProfile &b_sizes) {
          return batch_size >= b_sizes.min_batch_size && batch_size <= b_sizes.max_batch_size;
        }
    );

    if (iter != optimization_profiles_.end()) {
      auto profile_idx = std::distance(optimization_profiles_.begin(), iter);
      return profile_idx;
    }

    throw InvalidArgument("Could not find matching profile for batch size: " + std::to_string(batch_size));
  }

 private:
  std::vector<settings::OptimizationProfile> optimization_profiles_;
};

}