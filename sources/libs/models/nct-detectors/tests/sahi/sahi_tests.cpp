#include <gtest/gtest.h>
#include <nct_detectors/sahi/sahi_calculator.hpp>

namespace nct::ml::detector {

struct GridTestParameters {
  float x_overlap{};
  float y_overlap{};
  std::string inset_resolution{};
  Resolution frame_resolution{};
  SAHIGrid expected_grid{};
};

class GridBuilder {
 public:
  GridBuilder(const int grid_size) : grid_(grid_size) {}

  GridBuilder& Add(int x1, int y1, int x2, int y2) {
    grid_.insets.emplace_back(x1, y1, x2, y2);
    return *this;
  }

  operator SAHIGrid() const { return grid_; }

 private:
  SAHIGrid grid_;
};

class SAHICalculatorGridTest : public testing::TestWithParam<GridTestParameters> {};

TEST_P(SAHICalculatorGridTest, CheckGridCalculations) {
  // Given:
  const auto& test_data = GetParam();
  const SAHICalculator unit{test_data.inset_resolution, test_data.x_overlap, test_data.y_overlap};

  // When:
  const auto result = unit.get_grid(test_data.frame_resolution);

  // Then:
  EXPECT_EQ(result, test_data.expected_grid);
};

INSTANTIATE_TEST_SUITE_P(
    DifferentGridScenarios, SAHICalculatorGridTest,
    testing::Values(
        // frame smaller than inset
        GridTestParameters{0.0, 0.0, "200x200", Resolution(100, 100), GridBuilder(1).Add(0, 0, 100, 100)},
        // frame same size as inset
        GridTestParameters{0.0, 0.0, "100x100", Resolution(100, 100), GridBuilder(1).Add(0, 0, 100, 100)},
        // grid without overlap
        GridTestParameters{0.0, 0.0, "50x50", Resolution(100, 100),
                           GridBuilder(5)
                               .Add(0, 0, 100, 100)
                               .Add(0, 0, 50, 50)
                               .Add(50, 0, 100, 50)
                               .Add(0, 50, 50, 100)
                               .Add(50, 50, 100, 100)},
        // grid with X overlap
        GridTestParameters{0.2, 0.0, "50x50", Resolution(100, 100),
                           GridBuilder(7)
                               .Add(0, 0, 100, 100)
                               .Add(0, 0, 50, 50)
                               .Add(40, 0, 90, 50)
                               .Add(50, 0, 100, 50)
                               .Add(0, 50, 50, 100)
                               .Add(40, 50, 90, 100)
                               .Add(50, 50, 100, 100)},
        // grid with Y overlap
        GridTestParameters{0.0, 0.4, "50x50", Resolution(100, 100),
                           GridBuilder(7)
                               .Add(0, 0, 100, 100)
                               .Add(0, 0, 50, 50)
                               .Add(50, 0, 100, 50)
                               .Add(0, 30, 50, 80)
                               .Add(50, 30, 100, 80)
                               .Add(0, 50, 50, 100)
                               .Add(50, 50, 100, 100)},
        // grid with X and Y overlap
        GridTestParameters{0.1, 0.3, "50x50", Resolution(100, 100),
                           GridBuilder(10)
                               .Add(0, 0, 100, 100)
                               .Add(0, 0, 50, 50)
                               .Add(45, 0, 95, 50)
                               .Add(50, 0, 100, 50)
                               .Add(0, 35, 50, 85)
                               .Add(45, 35, 95, 85)
                               .Add(50, 35, 100, 85)
                               .Add(0, 50, 50, 100)
                               .Add(45, 50, 95, 100)
                               .Add(50, 50, 100, 100)}));

struct IndexesTestParameters {
  SAHIGrids input_grids{};
  int max_batch_size{};
  InferenceRunParameters expected_parameters{};
};

SAHIGrids create_grids(const std::vector<int> sizes) {
  SAHIGrids grids(sizes.size());

  for (int idx = 0; idx < sizes.size(); ++idx) {
    grids[idx].insets.resize(sizes[idx]);
  }

  return grids;
}

class SAHICalculatorIndexesTest : public testing::TestWithParam<IndexesTestParameters> {};

class SAHICalculatorCorrectIndexesTest : public SAHICalculatorIndexesTest {};

TEST_P(SAHICalculatorCorrectIndexesTest, CheckCorrectIndexesCalculations) {
  // Given:
  const auto& test_data = GetParam();

  // When:
  const auto result =
      SAHICalculator::calculate_inference_run_parameters(test_data.input_grids, test_data.max_batch_size);

  // Then:
  EXPECT_EQ(result, test_data.expected_parameters);
};

INSTANTIATE_TEST_SUITE_P(
    CorrectGridScenarios, SAHICalculatorCorrectIndexesTest,
    testing::Values(
        // just 1 SAHI grid in one batch
        IndexesTestParameters{create_grids({70}), 90, InferenceRunParameters{{1}, {70}}},
        // all SAHI frames in 1 batch
        IndexesTestParameters{create_grids({10, 10, 10, 10, 10, 10}), 90, InferenceRunParameters{{6}, {60}}},
        // all SAHI frames in 2 batches
        IndexesTestParameters{create_grids({20, 30, 25, 25, 25, 25, 30}), 100,
                              InferenceRunParameters{{4, 7}, {100, 80}}},
        // all SAHI frames in 3 batches
        IndexesTestParameters{create_grids({20, 30, 25, 25, 25, 25, 30}), 90,
                              InferenceRunParameters{{3, 6, 7}, {75, 75, 30}}},
        // each SAHI grid in separate
        IndexesTestParameters{create_grids({10, 10, 10, 10, 10, 10}), 10,
                              InferenceRunParameters{{1, 2, 3, 4, 5, 6}, {10, 10, 10, 10, 10, 10}}}));

class SAHICalculatorIncorrectIndexesTest : public SAHICalculatorIndexesTest {};

TEST_P(SAHICalculatorIncorrectIndexesTest, CheckIncorrectIndexesCalculations) {
  // Given:
  const auto& test_data = GetParam();

  // When -> Then
  EXPECT_THROW(SAHICalculator::calculate_inference_run_parameters(test_data.input_grids, test_data.max_batch_size),
               SAHICalculationError);
};

INSTANTIATE_TEST_SUITE_P(IncorrectGridScenarios, SAHICalculatorIncorrectIndexesTest,
                         testing::Values(
                             // empty input grids
                             IndexesTestParameters{create_grids({}), 90, {}},
                             // first SAHI grid too big
                             IndexesTestParameters{create_grids({100, 10, 20, 30}), 90, {}},
                             // SAHI grid in teh middle too big
                             IndexesTestParameters{create_grids({10, 20, 30, 100, 90}), 90, {}},
                             // last SAHI grid too big
                             IndexesTestParameters{create_grids({10, 20, 30, 100}), 90, {}}));

//////////

struct TotalInsetsTestParameters {
  SAHIGrids input_grids{};
  int total_insets_number{};
};

class SAHICalculatorTotalInsetsTest : public testing::TestWithParam<TotalInsetsTestParameters> {};

TEST_P(SAHICalculatorTotalInsetsTest, CheckTotalInsetsCalculations) {
  // Given:
  const auto& test_data = GetParam();

  // When:
  const auto result = SAHICalculator::get_total_insets_number(test_data.input_grids);

  // Then:
  EXPECT_EQ(result, test_data.total_insets_number);
};

INSTANTIATE_TEST_SUITE_P(TotalInsetsScenarios, SAHICalculatorTotalInsetsTest,
                         testing::Values(
                             // empty grids set
                             TotalInsetsTestParameters{create_grids({}), 0},
                             // one grid set
                             TotalInsetsTestParameters{create_grids({25}), 25},
                             // many grids set
                             TotalInsetsTestParameters{create_grids({25, 15, 30}), 70},
                             TotalInsetsTestParameters{create_grids({25, 7, 4, 100, 22}), 158}));
}