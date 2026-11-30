#pragma once

#include <nct_core/geometry/primitives.hpp>

namespace nct::ml::pose {

struct ExtractedSkeleton {
  std::array<Point<int>, 18> points;
  std::array<float, 18> scores;
};

using ExtractedSkeletons = std::vector<ExtractedSkeleton>;

}