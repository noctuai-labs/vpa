#include <nct_detectors/sahi/sahi_calculator.hpp>
#include <nct_core/log.hpp>
#include <fmt/format.h>

#include <cmath>
#include <numeric>

namespace nct::ml::detector {

namespace {
constexpr std::string_view LOG_TAG = "SAHI_Calculator";
}

InferenceRunParameters::InferenceRunParameters(const std::vector<int>& indexes, const std::vector<int>& batch_sizes)
    : indexes_{indexes}, batch_sizes_{batch_sizes} {
  if (indexes_.size() != batch_sizes_.size()) {
    const std::string message{
        fmt::format("Inconsistency found during creation of InferenceRunParameters: number of indexes = {} is "
                    "different than number of "
                    "batch sizes = {}",
                    indexes_.size(), batch_sizes_.size())};
    Log::error(LOG_TAG, message);
    throw SAHICalculationError(message);
  }
}

void InferenceRunParameters::add(int index, int batch_size) {
  indexes_.push_back(index);
  batch_sizes_.push_back(batch_size);
}

int InferenceRunParameters::size() const {
  if (indexes_.size() != batch_sizes_.size()) {
    const std::string message{
        fmt::format("Inconsistency found in InferenceRunParameters: number of indexes = {} is different than number of "
                    "batch sizes = {}",
                    indexes_.size(), batch_sizes_.size())};
    Log::error(LOG_TAG, message);
    throw SAHICalculationError(message);
  }
  return indexes_.size();
}

int InferenceRunParameters::get_index(const int index_number) const { return indexes_.at(index_number); }

int InferenceRunParameters::get_batch_size(const int batch_size_number) const {
  return batch_sizes_.at(batch_size_number);
}

bool InferenceRunParameters::operator==(const InferenceRunParameters& rhs) const {
  return indexes_ == rhs.indexes_ && batch_sizes_ == rhs.batch_sizes_;
}

SAHICalculator::SAHICalculator(const std::string& resolution, const float x_overlap, const float y_overlap)
    : insets_resolution_{resolution}, x_overlap_{x_overlap}, y_overlap_{y_overlap} {}

SAHIGrid SAHICalculator::get_grid(const Resolution& frame_resolution) const {
  const Resolution grid_resolution{calculate_grid_resolution(frame_resolution)};
  // we add 1 to grid size because we take entire frame as well
  const int grid_size = ((grid_resolution.width * grid_resolution.height) == 1)
                            ? 1
                            : (grid_resolution.width * grid_resolution.height + 1);

  SAHIGrid grid{grid_size};
  add_entire_frame(grid, frame_resolution);

  if (grid_size == 1) {
    return grid;
  }

  Point<int> inset_top_left_point(0, 0);

  for (int y_idx = 0; y_idx < grid_resolution.height; y_idx++) {
    if (y_idx == (grid_resolution.height - 1)) {
      // adjust to not exceed frame resolution in Y direction
      inset_top_left_point.y = frame_resolution.height - insets_resolution_.height;
    }
    for (int x_idx = 0; x_idx < (grid_resolution.width - 1); x_idx++) {
      grid.insets.emplace_back(inset_top_left_point, insets_resolution_.width, insets_resolution_.height);
      inset_top_left_point.x += (1 - x_overlap_) * insets_resolution_.width;
    }
    // adjust to not exceed frame resolution in X direction
    inset_top_left_point.x = frame_resolution.width - insets_resolution_.width;
    grid.insets.emplace_back(inset_top_left_point, insets_resolution_.width, insets_resolution_.height);
    inset_top_left_point.x = 0;
    inset_top_left_point.y += (1 - y_overlap_) * insets_resolution_.height;
  }

  if (grid.size() != grid_size) {
    const std::string message{
        fmt::format("Calculated SAHI grid size ({}) and inserted insets number ({}) are different. Something went "
                    "wrong with an algorithm",
                    grid_size, grid.size())};
    Log::error(LOG_TAG, message);
    throw SAHICalculationError(message);
  }

  Log::debug(LOG_TAG, fmt::format("Calculated grid of {} insets: entire frame + {} insets with resolution {}x{} and "
                                  "overlap in directions: X={} , y={}",
                                  grid_size, (grid_size - 1), insets_resolution_.width, insets_resolution_.height,
                                  x_overlap_, y_overlap_));

  for (int idx = 0; idx < grid.size(); ++idx) {
    Log::trace(LOG_TAG, fmt::format("[{}] {}", idx, grid.insets[idx]));
  }

  return grid;
}

InferenceRunParameters SAHICalculator::calculate_inference_run_parameters(const SAHIGrids& grids,
                                                                          const int max_batch_size) {
  if (grids.size() == 0) {
    const std::string message("Cannot calculate indexes for empty set of SAHI grids");
    Log::error(LOG_TAG, message);
    throw SAHICalculationError(message);
  }

  InferenceRunParameters parameters{};
  int inference_run_size{0};

  for (int idx = 0; idx < grids.size(); ++idx) {
    if (inference_run_size + grids[idx].size() > max_batch_size) {
      if (grids[idx].size() > max_batch_size) {
        const std::string message{fmt::format(
            "SAHI grid with index {} has {} insets which is too many to run in one inference - max {} insets", idx,
            grids[idx].size(), max_batch_size)};
        Log::error(LOG_TAG, message);
        throw SAHICalculationError(message);
      } else {
        parameters.add(idx, inference_run_size);
        inference_run_size = grids[idx].size();
      }
    } else {
      inference_run_size += grids[idx].size();
    }
  }
  // add the last index and batch size
  parameters.add(grids.size(), inference_run_size);

  return parameters;
}

int SAHICalculator::get_total_insets_number(const SAHIGrids& grids) {
  return std::accumulate(grids.begin(), grids.end(), 0, [](const int current_number, const SAHIGrid& next_grid) {
    return current_number + next_grid.size();
  });
}

Resolution SAHICalculator::calculate_grid_resolution(const Resolution& frame_resolution) const {
  int x_dir_insets{1};
  int y_dir_insets{1};

  if (insets_resolution_.width < frame_resolution.width) {
    x_dir_insets = 1 + static_cast<int>(std::ceil((frame_resolution.width - insets_resolution_.width) /
                                                  ((1 - x_overlap_) * insets_resolution_.width)));
  }
  if (insets_resolution_.height < frame_resolution.height) {
    y_dir_insets = 1 + static_cast<int>(std::ceil((frame_resolution.height - insets_resolution_.height) /
                                                  ((1 - y_overlap_) * insets_resolution_.height)));
  }

  Log::debug(LOG_TAG, fmt::format("Calculated grid resolution: {}x{}", x_dir_insets, y_dir_insets));

  return Resolution(x_dir_insets, y_dir_insets);
}

void SAHICalculator::add_entire_frame(SAHIGrid& grid, const Resolution& frame_resolution) const {
  grid.insets.emplace_back(Point<int>(0, 0), frame_resolution.width, frame_resolution.height);
}

}