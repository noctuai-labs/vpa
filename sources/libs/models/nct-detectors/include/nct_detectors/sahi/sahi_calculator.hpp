#pragma once
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/exceptions.hpp>

#include <string>
#include <vector>

namespace nct::ml::detector {

struct SAHIGrid {
  SAHIGrid() = default;
  SAHIGrid(const int insets_number) { insets.reserve(insets_number); }

  int size() const { return insets.size(); }
  bool operator==(const SAHIGrid& rhs) const { return insets == rhs.insets; }

  std::vector<AbsoluteBox> insets{};
};

using SAHIGrids = std::vector<SAHIGrid>;

class InferenceRunParameters {
 public:
  InferenceRunParameters() = default;
  InferenceRunParameters(const std::vector<int>& indexes, const std::vector<int>& batch_sizes);

  void add(int index, int batch_size);

  int size() const;
  int get_index(const int index_number) const;
  int get_batch_size(const int batch_size_number) const;

  bool operator==(const InferenceRunParameters& rhs) const;

 private:
  std::vector<int> indexes_{};
  std::vector<int> batch_sizes_{};
};

class SAHICalculator {
 public:
  SAHICalculator(const std::string& resolution, const float x_overlap, const float y_overlap);

  SAHIGrid get_grid(const Resolution& frame_resolution) const;
  static InferenceRunParameters calculate_inference_run_parameters(const SAHIGrids& grids, const int max_batch_size);
  static int get_total_insets_number(const SAHIGrids& grids);

 private:
  Resolution calculate_grid_resolution(const Resolution& frame_resolution) const;
  void add_entire_frame(SAHIGrid& grid, const Resolution& frame_resolution) const;

  const Resolution insets_resolution_;
  const float x_overlap_;
  const float y_overlap_;
};

class SAHICalculationError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

}