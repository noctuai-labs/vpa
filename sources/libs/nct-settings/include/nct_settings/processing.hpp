#pragma once

#include "nct_settings/settings.hpp"

#include <nct_core/geometry/primitives.hpp>
#include <nct_core/task.hpp>
#include <nct_administration/task_requirements.hpp>
#include <vector>
#include <string>
#include <tuple>

namespace nct::settings {

enum class DecodingCompute { GPU, CPU };

class Processing {
 public:
  Resolution processing_resolution = Resolution(1920, 1080);
  bool input_live = true;
  DecodingCompute decoding_compute = DecodingCompute::GPU;
  int max_num_streams = 40;
  Analytics analytics = {};
  bool use_tracker = true;

  bool operator==(const Processing &rhs) const {
    return std::tie(input_live, decoding_compute, max_num_streams, analytics, use_tracker) ==
           std::tie(rhs.input_live, rhs.decoding_compute, rhs.max_num_streams, rhs.analytics, rhs.use_tracker);
  }

  bool operator!=(const Processing &rhs) const { return !(rhs == *this); }
};

}