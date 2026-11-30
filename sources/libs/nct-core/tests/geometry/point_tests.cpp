#include <gtest/gtest.h>
#include <nct_core/geometry/primitives.hpp>

namespace nct {
template <typename T>
void check_point(Point<T> point, T x, T y);

TEST(PointTest, create_simple_integer) {
  auto point = Point<int>(10, 10);
  check_point(point, 10, 10);
};

TEST(PointTest, equals_operator_integer) {
  auto point = Point<int>(10, 10);
  auto equal_point = Point<int>(10, 10);
  auto different_point = Point<int>(10, 20);

  ASSERT_TRUE(point == equal_point);
  ASSERT_TRUE(point == point);
  ASSERT_FALSE(point == different_point);
}

template <typename T>
void check_point(Point<T> point, T x, T y) {
  ASSERT_EQ(point.x, x);
  ASSERT_EQ(point.y, y);
}
}