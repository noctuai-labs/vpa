#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessing/skeletons_filter.hpp>

namespace nct::ml::pose {

class SkeletonFilterTests : public ::testing::Test {

 protected:
  [[nodiscard]] Skeleton create_skeleton(float total_conf) {
    auto points = Skeleton::SkeletonPoints();
    points[0].score = total_conf;

    return Skeleton(std::move(points));
  }
};

TEST_F(SkeletonFilterTests, CheckRemovedBellowConfidence) {
//  given:
  auto skeletons_batch = std::vector<Skeletons>{
      {create_skeleton(1.5f), create_skeleton(0.3f)}
  };

  auto parameters = std::vector<PostprocessingParams>{
      PostprocessingParams{1.0f, 5}
  };

  auto filter = SkeletonsFilter();

//  when:
  auto filtered = filter.run(skeletons_batch, parameters);

//  then:
  ASSERT_EQ(filtered.size(), 1);

  auto skeletons = filtered[0];

  ASSERT_EQ(skeletons.size(), 1);
  EXPECT_EQ(skeletons[0].score_sum, 1.5f);
}

TEST_F(SkeletonFilterTests, CheckIfClearsIfExceedsMaxNum) {
//  given:
  auto skeletons_batch = std::vector<Skeletons>{
      {
          create_skeleton(5.0f),
          create_skeleton(4.0f),
          create_skeleton(3.0f),
          create_skeleton(2.0f),
          create_skeleton(1.0f),
          create_skeleton(0.3f)
      }
  };

  auto parameters = std::vector<PostprocessingParams>{
      PostprocessingParams{1.0f, 3}
  };

  auto filter = SkeletonsFilter();

//  when:
  auto filtered = filter.run(skeletons_batch, parameters);

//  then:
  ASSERT_EQ(filtered.size(), 1);

  auto expected_b0 = Skeletons({
                                   create_skeleton(5.0f),
                                   create_skeleton(4.0f),
                                   create_skeleton(3.0f)
                               });

  EXPECT_EQ(filtered[0], expected_b0);
}

TEST_F(SkeletonFilterTests, CheclIfWorksWithBatch) {
//  given:
  auto skeletons_batch = std::vector<Skeletons>{
      {
          create_skeleton(5.0f),
          create_skeleton(4.0f),
          create_skeleton(3.0f),
          create_skeleton(2.0f),
          create_skeleton(0.1f),
          create_skeleton(0.2f)
      },
      {
          create_skeleton(10.0f),
          create_skeleton(8.0f),
          create_skeleton(6.0f),
          create_skeleton(4.0f),
          create_skeleton(0.1f),
          create_skeleton(0.2f)
      }
  };

  auto parameters = std::vector<PostprocessingParams>{
      PostprocessingParams{1.0f, 2},
      PostprocessingParams{10.0f, 2}
  };

  auto filter = SkeletonsFilter();

//  when:
  auto filtered = filter.run(skeletons_batch, parameters);

//  then:
  ASSERT_EQ(filtered.size(), 2);

  auto expected_b0 = Skeletons({
                                   create_skeleton(5.0f),
                                   create_skeleton(4.0f)
                               });

  auto expected_b1 = Skeletons({
                                   create_skeleton(10.0f)
                               });

  EXPECT_EQ(filtered[0], expected_b0);
  EXPECT_EQ(filtered[1], expected_b1);
}

TEST_F(SkeletonFilterTests, CheckIfThrowsOnInvalidBatch) {
  auto filter = SkeletonsFilter();

  EXPECT_THROW(
      auto result = filter.run(std::vector<Skeletons>(4), std::vector<PostprocessingParams>(1)),
      InvalidArgument
  );

  EXPECT_THROW(
      auto result = filter.run(std::vector<Skeletons>(4), std::vector<PostprocessingParams>(7)),
      InvalidArgument
  );
}

}