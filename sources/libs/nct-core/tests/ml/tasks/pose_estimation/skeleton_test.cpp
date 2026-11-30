#include <gtest/gtest.h>
#include <nct_core/ml/tasks/pose_estimation.hpp>

namespace nct::ml::pose {

class SkeletonTests : public ::testing::Test {

};

TEST_F(SkeletonTests, CheckCenterPointCalc) {
//  given:

  auto points = Skeleton::SkeletonPoints();
  points[0] = SkeletonPoint{AbsolutePoint(10, 20), 1.f};
  points[1] = SkeletonPoint{AbsolutePoint(50, 0), 1.f};

  auto skeleton = Skeleton(std::move(points));

//  when:
  auto center_point = skeleton.get_center_point();
// then:
  EXPECT_EQ(center_point, AbsolutePoint(30, 10));
}

TEST_F(SkeletonTests, CheckCenterPoint0) {
//  given:
  auto skeleton = Skeleton();

//  when:
  auto center_point = skeleton.get_center_point();
// then:
  EXPECT_EQ(center_point, AbsolutePoint(0, 0));
}

TEST_F(SkeletonTests, CheckPointTransformation) {
//  given:
  auto points = Skeleton::SkeletonPoints();
  points[0] = SkeletonPoint{AbsolutePoint(10, 20), 1.f};
  points[1] = SkeletonPoint{AbsolutePoint(50, 0), 1.f};

  auto skeleton = Skeleton(std::move(points));

//  when:
  skeleton.apply_point_transformation([](const AbsolutePoint &point) {
    return AbsolutePoint(
        point.x * 100,
        point.y * 150
    );
  });

  // then:
  EXPECT_EQ(skeleton.points[0].coords, AbsolutePoint(1000, 3000));
  EXPECT_EQ(skeleton.points[1].coords, AbsolutePoint(5000, 0));

  for (auto idx = 2; idx < Skeleton::length; idx++) {
    EXPECT_EQ(skeleton.points[idx].coords, AbsolutePoint(0, 0));
  }
}

TEST_F(SkeletonTests, CheckNumValidPoints0) {
//  given:
  auto skeleton = Skeleton();

// then:
  EXPECT_EQ(skeleton.num_valid_points, 0);
}

TEST_F(SkeletonTests, CheckNumValidPoints) {
//  given:
  auto points = Skeleton::SkeletonPoints();
  points[0] = SkeletonPoint{AbsolutePoint(10, 20), 1.f};
  points[1] = SkeletonPoint{AbsolutePoint(50, 0), 1.f};

  auto skeleton = Skeleton(std::move(points));

  // then:
  EXPECT_EQ(skeleton.num_valid_points, 2);
}

TEST_F(SkeletonTests, CekckBoundingBox) {
//  given:
  auto points = Skeleton::SkeletonPoints();
  points[0] = SkeletonPoint{AbsolutePoint(10, 20), 1.f};
  points[1] = SkeletonPoint{AbsolutePoint(50, 0), 1.f};

  auto skeleton = Skeleton(std::move(points));

  // then:
  EXPECT_EQ(skeleton.bbox, AbsoluteBox(AbsolutePoint(10, 0), AbsolutePoint(50, 20)));
}

TEST_F(SkeletonTests, CekckBoundingBoxZeroConfidenceSkipped) {
//  given:
  auto points = Skeleton::SkeletonPoints();
  points[0] = SkeletonPoint{AbsolutePoint(10, 20), 1.f};
  points[1] = SkeletonPoint{AbsolutePoint(50, 0), 1.f};
  points[2] = SkeletonPoint{AbsolutePoint(100, 100), 0.f};

  auto skeleton = Skeleton(std::move(points));

  // then:
  EXPECT_EQ(skeleton.bbox, AbsoluteBox(AbsolutePoint(10, 0), AbsolutePoint(50, 20)));
}

TEST_F(SkeletonTests, CheckBoundingBoxWithIntermidiatePoints) {
//  given:
  auto points = Skeleton::SkeletonPoints();
  points[0] = SkeletonPoint{AbsolutePoint(10, 20), 1.f};
  points[1] = SkeletonPoint{AbsolutePoint(50, 0), 1.f};
  points[2] = SkeletonPoint{AbsolutePoint(100, 100), 0.f};
  points[3] = SkeletonPoint{AbsolutePoint(15, 15), 0.6f};
  points[4] = SkeletonPoint{AbsolutePoint(45, 10), 0.8f};

  auto skeleton = Skeleton(std::move(points));

  // then:
  EXPECT_EQ(skeleton.bbox, AbsoluteBox(AbsolutePoint(10, 0), AbsolutePoint(50, 20)));
}

TEST_F(SkeletonTests, CheckBoundingBoxWithOutPointsLowerConfidence) {
//  given:
  auto points = Skeleton::SkeletonPoints();
  points[0] = SkeletonPoint{AbsolutePoint(10, 20), 0.8f};
  points[1] = SkeletonPoint{AbsolutePoint(50, 0), 0.5f};
  points[2] = SkeletonPoint{AbsolutePoint(100, 100), 0.f};
  points[3] = SkeletonPoint{AbsolutePoint(15, 15), 0.6f};
  points[4] = SkeletonPoint{AbsolutePoint(45, 10), 0.8f};

  auto skeleton = Skeleton(std::move(points));

  // then:
  EXPECT_EQ(skeleton.bbox, AbsoluteBox(AbsolutePoint(10, 0), AbsolutePoint(50, 20)));
}

TEST_F(SkeletonTests, CheckBoundingBoxSinglePoint) {
//  given:
  auto points = Skeleton::SkeletonPoints();
  points[0] = SkeletonPoint{AbsolutePoint(10, 20), 0.8f};

  auto skeleton = Skeleton(std::move(points));

  // then:
  EXPECT_EQ(skeleton.bbox, std::nullopt);
}

TEST_F(SkeletonTests, CheckSkeletonWithoutValidPoints) {
//  given:
  auto skeleton = Skeleton(Skeleton::SkeletonPoints());

  // then:
  EXPECT_EQ(skeleton.bbox, std::nullopt);
}
}