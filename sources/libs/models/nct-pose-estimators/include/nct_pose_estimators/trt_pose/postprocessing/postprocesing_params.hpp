#pragma once

namespace nct::ml::pose {

struct PostprocessingParams {
  float min_total_confidence = 1.0f;
  int max_skeletons = 5;
};

}