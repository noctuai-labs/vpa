#include <gtest/gtest.h>
#include <nct_core/ml/tasks/action_recognition.hpp>

namespace nct::ml {

class SkeletonSequenceTest : public ::testing::Test {};

Skeleton create_dummy_skeleton(const AbsolutePoint &point, float score) {
  auto point_array = std::array<SkeletonPoint, Skeleton::length>();
  point_array.fill(SkeletonPoint{point, score});
  return Skeleton(std::move(point_array));
}

Skeleton create_skeleton_for_bbox(const AbsoluteBox &box, float score) {
  static_assert(Skeleton::length >= 2);
  auto point_array = std::array<SkeletonPoint, Skeleton::length>();
  point_array[0] = SkeletonPoint{box.top_left, score};
  point_array[1] = SkeletonPoint{box.bottom_right, score};

  return Skeleton(std::move(point_array));
}

TEST_F(SkeletonSequenceTest, CheckAddingSkeletonToSequence) {
  //  given:
  auto sequence = SkeletonSequence(10);
  auto skeletons = std::vector<Skeleton>(
      {create_dummy_skeleton(AbsolutePoint(1, 1), 1.0f), create_dummy_skeleton(AbsolutePoint(2, 2), 0.5f)});
  //  when:
  sequence.add_skeleton(skeletons[0]);
  sequence.add_skeleton(skeletons[1]);

  //  then:
  ASSERT_EQ(sequence.size(), 2);

  for (auto idx = 0; idx < 8; idx++) {
    EXPECT_EQ(sequence[idx], Skeleton());  // Checks if at the begining there is still empty skeleton
  }
  EXPECT_EQ(sequence[8], skeletons[0]);
  EXPECT_EQ(sequence[9], skeletons[1]);
}

TEST_F(SkeletonSequenceTest, CheckAddingItemsToSequenceWithOverflow) {
  //  given:
  const size_t length = 10;
  auto sequence = SkeletonSequence(length);

  //  when:
  for (auto i = 0; i < length * 2; i++) {
    sequence.add_skeleton(create_dummy_skeleton(AbsolutePoint(i, i), i));
  }

  //  then:
  ASSERT_EQ(sequence.size(), length);

  for (auto idx = 0; idx < length; idx++) {
    EXPECT_EQ(sequence[idx], create_dummy_skeleton(AbsolutePoint(idx + length, idx + length), idx + length));
  }
}

TEST_F(SkeletonSequenceTest, checkEmpty) {
  //  given:
  auto sequence = SkeletonSequence();

  //  then:
  EXPECT_EQ(sequence.size(), 0);
}

TEST_F(SkeletonSequenceTest, checkEmptySequenceBbox) {
  //  given:
  auto skeleton_bbox = AbsoluteBox(0, 0, 10, 10);
  auto sequence = SkeletonSequence();

  //  then:
  EXPECT_EQ(sequence.bbox, AbsoluteBox(0, 0, 0, 0));
}

TEST_F(SkeletonSequenceTest, CheckSequenceBboxSkeletonWithNoValidPoints) {
  //  given:
  auto skeleton_bbox = AbsoluteBox(0, 0, 10, 10);
  auto sequence = SkeletonSequence();

  //  when:
  sequence.add_skeleton(create_skeleton_for_bbox(skeleton_bbox, .0f));

  //  then:
  EXPECT_EQ(sequence.bbox, AbsoluteBox(0, 0, 0, 0));
}

TEST_F(SkeletonSequenceTest, checkSingleSkeletonBbox) {
  //  given:
  auto skeleton_bbox = AbsoluteBox(0, 0, 10, 10);
  auto sequence = SkeletonSequence();

  //  when:
  sequence.add_skeleton(create_skeleton_for_bbox(skeleton_bbox, 1.0f));

  //  then:
  EXPECT_EQ(sequence.bbox, skeleton_bbox);
}

TEST_F(SkeletonSequenceTest, checkBoundingBox2Skeletons) {
  //  given:
  auto sequence = SkeletonSequence();

  //  when:
  sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(0, 10, 20, 30), 1.0f));
  sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(0, 5, 40, 80), 1.0f));

  //  then:
  EXPECT_EQ(sequence.bbox, AbsoluteBox(0, 5, 40, 80));
}

TEST_F(SkeletonSequenceTest, checkBoundingBoxOverflown) {
  //  given:
  auto sequence = SkeletonSequence();

  //  when:
  sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(0, 0, 1, 1), 1.0f));

  for (auto i = 0; i < sequence.max_length; i++) {
    sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(1, 1, 2, 2), 0.f));
  }

  sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(10, 10, 20, 20), 1.0f));
  sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(10, 10, 40, 40), 1.0f));

  //  then:
  EXPECT_EQ(sequence.bbox, AbsoluteBox(10, 10, 40, 40));
}

TEST_F(SkeletonSequenceTest, checkIfOverflownBoxesCanResetBox) {
  //  given:
  auto sequence = SkeletonSequence();

  //  when:
  sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(10, 10, 20, 20), 1.0f));
  sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(10, 10, 40, 40), 1.0f));

  for (auto i = 0; i < sequence.max_length; i++) {
    sequence.add_skeleton(create_skeleton_for_bbox(AbsoluteBox(1, 1, 2, 2), 0.f));
  }

  //  then:
  EXPECT_EQ(sequence.bbox, AbsoluteBox(0, 0, 0, 0));
}
}