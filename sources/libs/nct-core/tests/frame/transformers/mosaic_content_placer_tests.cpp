#include <nct_core/frames/transformers/mosaicer.hpp>
#include <gtest/gtest.h>

namespace nct::frames {

using ml::ObjectID;

class SimpleContentPlacerTests : public ::testing::Test {};

TEST_F(SimpleContentPlacerTests, CheckArrangementOnNotEntireFrame) {
  //  given:
  auto objects = std::vector<ObjectID>(2);
  auto arranger = MosaicArranger(1, 2, 2);

  //  when:
  auto result = arranger.place_objects(objects);

  //  then:

  ASSERT_EQ(result.placements.size(), 2);

  EXPECT_EQ(result.filled_frames, 1);
  EXPECT_EQ(result.placements[0], CellIndex(0, 0, 0));
  EXPECT_EQ(result.placements[1], CellIndex(0, 0, 1));
}

TEST_F(SimpleContentPlacerTests, CheckArrangementOnFullFrame) {
  //  given:
  auto objects = std::vector<ObjectID>(4);
  auto arranger = MosaicArranger(1, 2, 2);

  //  when:
  auto result = arranger.place_objects(objects);

  //  then:

  ASSERT_EQ(result.placements.size(), 4);

  EXPECT_EQ(result.filled_frames, 1);
  EXPECT_EQ(result.placements[0], CellIndex(0, 0, 0));
  EXPECT_EQ(result.placements[1], CellIndex(0, 0, 1));
  EXPECT_EQ(result.placements[2], CellIndex(0, 1, 0));
  EXPECT_EQ(result.placements[3], CellIndex(0, 1, 1));
}

TEST_F(SimpleContentPlacerTests, CheckArrangementOnMultipleFrames) {
  //  given:
  auto objects = std::vector<ObjectID>(6);
  auto arranger = MosaicArranger(2, 2, 2);

  //  when:
  auto result = arranger.place_objects(objects);

  //  then:

  ASSERT_EQ(result.placements.size(), 6);

  EXPECT_EQ(result.filled_frames, 2);
  EXPECT_EQ(result.placements[0], CellIndex(0, 0, 0));
  EXPECT_EQ(result.placements[1], CellIndex(0, 0, 1));
  EXPECT_EQ(result.placements[2], CellIndex(0, 1, 0));
  EXPECT_EQ(result.placements[3], CellIndex(0, 1, 1));
  EXPECT_EQ(result.placements[4], CellIndex(1, 0, 0));
  EXPECT_EQ(result.placements[5], CellIndex(1, 0, 1));
}

TEST_F(SimpleContentPlacerTests, CheckThrowsIfExceedsCapacity) {
  //  given:
  auto objects = std::vector<ObjectID>(20);
  auto arranger = MosaicArranger(2, 2, 2);

  //  when:
  EXPECT_THROW(auto result = arranger.place_objects(objects), InvalidArgument);
}

TEST_F(SimpleContentPlacerTests, CheckEmptyObjects) {
  //  given:
  auto objects = std::vector<ObjectID>(0);
  auto arranger = MosaicArranger(2, 2, 2);

  //  when:
  auto result = arranger.place_objects(objects);

  //  then:
  EXPECT_EQ(result.filled_frames, 0);
  EXPECT_EQ(result.placements.size(), 0);
}
}