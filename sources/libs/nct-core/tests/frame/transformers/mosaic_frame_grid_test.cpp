#include <nct_core/frames/transformers/mosaicer.hpp>
#include <gtest/gtest.h>
#include "dummy_batched_frames.hpp"

namespace nct::frames {

class FrameGridTests : public ::testing::Test {

};

TEST_F(FrameGridTests, CheckSingleFrameDivision) {
//  given:
  auto frames = DummyBatchedFrames(1);
  Resolution frame_resolution(100, 100);
  Resolution grid(2, 2);

  auto frame_grid = MosaicFrameGrid(frames, frame_resolution, grid);

// then:
  EXPECT_EQ(AbsoluteBox(AbsolutePoint(0, 0), 50, 50), frame_grid.get_cell(CellIndex{0, 0, 0}).roi);
  EXPECT_EQ(AbsoluteBox(AbsolutePoint(50, 0), 50, 50), frame_grid.get_cell(CellIndex{0, 0, 1}).roi);
  EXPECT_EQ(AbsoluteBox(AbsolutePoint(0, 50), 50, 50), frame_grid.get_cell(CellIndex{0, 1, 0}).roi);
  EXPECT_EQ(AbsoluteBox(AbsolutePoint(50, 50), 50, 50), frame_grid.get_cell(CellIndex{0, 1, 1}).roi);
}

TEST_F(FrameGridTests, CheckSingleMultipleFramesDivision) {
//  given:
  auto frames = DummyBatchedFrames(2);
  Resolution frame_resolution(60, 60);
  Resolution grid(3, 2);

  auto frame_grid = MosaicFrameGrid(frames, frame_resolution, grid);

// then:
  for (uint32_t batch_idx = 0; batch_idx < 2; batch_idx++) {
    EXPECT_EQ(AbsoluteBox(AbsolutePoint(0, 0), 20, 30), frame_grid.get_cell(CellIndex{batch_idx, 0, 0}).roi);
    EXPECT_EQ(AbsoluteBox(AbsolutePoint(20, 0), 20, 30), frame_grid.get_cell(CellIndex{batch_idx, 0, 1}).roi);
    EXPECT_EQ(AbsoluteBox(AbsolutePoint(40, 0), 20, 30), frame_grid.get_cell(CellIndex{batch_idx, 0, 2}).roi);
    EXPECT_EQ(AbsoluteBox(AbsolutePoint(0, 30), 20, 30), frame_grid.get_cell(CellIndex{batch_idx, 1, 0}).roi);
    EXPECT_EQ(AbsoluteBox(AbsolutePoint(20, 30), 20, 30), frame_grid.get_cell(CellIndex{batch_idx, 1, 1}).roi);
    EXPECT_EQ(AbsoluteBox(AbsolutePoint(40, 30), 20, 30), frame_grid.get_cell(CellIndex{batch_idx, 1, 2}).roi);
  }
}

TEST_F(FrameGridTests, CheckPointToCellMapping) {
//  given:
  auto frames = DummyBatchedFrames(2);
  Resolution frame_resolution(100, 100);
  Resolution grid(3, 2);

  auto frame_grid = MosaicFrameGrid(frames, frame_resolution, grid);

//  then:

  EXPECT_EQ(frame_grid.get_cell_index(0, AbsolutePoint(10, 10)), CellIndex(0, 0, 0));
  EXPECT_EQ(frame_grid.get_cell_index(1, AbsolutePoint(10, 10)), CellIndex(1, 0, 0));

  EXPECT_EQ(frame_grid.get_cell_index(1, AbsolutePoint(70, 10)), CellIndex(1, 0, 2));
  EXPECT_EQ(frame_grid.get_cell_index(1, AbsolutePoint(70, 70)), CellIndex(1, 1, 2));

  EXPECT_EQ(frame_grid.get_cell_index(1, AbsolutePoint(70, 49)), CellIndex(1, 0, 2));
  EXPECT_EQ(frame_grid.get_cell_index(1, AbsolutePoint(70, 50)), CellIndex(1, 1, 2));
  EXPECT_EQ(frame_grid.get_cell_index(1, AbsolutePoint(70, 51)), CellIndex(1, 1, 2));
}
}