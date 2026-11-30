#pragma once
#include <nct_core/geometry/primitives.hpp>
#include <vector>

namespace nct::ml::pose {

struct TRTPoseModelConfig {
  Resolution input_resolution = Resolution(224, 224);
  Resolution cmap_resolution = Resolution(56, 56);
  Resolution paf_resolution = Resolution(56, 56);
  int num_body_parts = 18;
  int num_joints = 21;
};

using SkeletonMapping = std::vector<std::vector<int>>;

struct TRTPosePostprocessingConfig {
  int max_parts_per_type = 100;
  int max_objects_no = 100;
  int window_size = 5;
  float peak_threshold = 0.1;
  float score_threshold = 0.1;
  int num_integral_samples = 7;

  SkeletonMapping mapping = {
      {16, 14}, {14, 12}, {17, 15}, {15, 13}, {12, 13}, {6, 8},   {7, 9},
      {8, 10},  {9, 11},  {2, 3},   {1, 2},   {1, 3},   {2, 4},   {3, 5},
      {4, 6},   {5, 7},   {18, 1},  {18, 6},  {18, 7},  {18, 12}, {18, 13}};
};

}