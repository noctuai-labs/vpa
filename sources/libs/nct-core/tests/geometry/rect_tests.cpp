#include <gtest/gtest.h>
#include <nct_core/geometry/primitives.hpp>

namespace nct {
template<typename T>
void test_rect_int_x1y1x2y2(Rect<T> rectangle, T x1, T y1, T x2, T y2);
template<typename T>
void test_rect_int_point_wh(Rect<T> rectangle, Point<T> top_left, T w, T h);
template<typename T>
void test_rect_int_point_point(Rect<T> rectangle, Point<T> top_left, Point<T> bottom_right);

TEST(RectTest, create_simple_integer) {
  auto rectangle = Rect<int>(10, 10, 20, 20);

  EXPECT_EQ(rectangle.area, 100);
  test_rect_int_x1y1x2y2<int>(rectangle, 10, 10, 20, 20);
  test_rect_int_point_wh<int>(rectangle, Point<int>(10, 10), 10, 10);
  test_rect_int_point_point<int>(rectangle, Point<int>(10, 10), Point<int>(20, 20));
};

TEST(RectTest, create_simple_integer2) {
  auto rectangle = Rect<int>(Point<int>(10, 10), 10, 10);

  EXPECT_EQ(rectangle.area, 100);
  test_rect_int_x1y1x2y2<int>(rectangle, 10, 10, 20, 20);
  test_rect_int_point_wh<int>(rectangle, Point<int>(10, 10), 10, 10);
  test_rect_int_point_point<int>(rectangle, Point<int>(10, 10), Point<int>(20, 20));
};

TEST(RectTest, create_simple_integer3) {
  auto rectangle = Rect<int>(Point<int>(10, 10), Point<int>(20, 20));

  EXPECT_EQ(rectangle.area, 100);
  test_rect_int_x1y1x2y2<int>(rectangle, 10, 10, 20, 20);
  test_rect_int_point_wh<int>(rectangle, Point<int>(10, 10), 10, 10);
  test_rect_int_point_point<int>(rectangle, Point<int>(10, 10), Point<int>(20, 20));
};

TEST(RectTest, operator_equals_) {
  auto rectangle = Rect<int>(Point<int>(10, 10), Point<int>(20, 20));
  auto equal_rectangle = Rect<int>(10, 10, 20, 20);
  auto different_rectangle = Rect<int>(20, 20, 30, 30);

  EXPECT_TRUE(rectangle == rectangle);
  EXPECT_TRUE(rectangle == equal_rectangle);
  EXPECT_FALSE(rectangle == different_rectangle);
};

TEST(RectTest, operator_multiply) {
  auto base_rectangle = Rect<int>(Point<int>(10, 10), Point<int>(20, 20));
  auto expected_rectangle = Rect<int>(Point<int>(10, 10), Point<int>(30, 30));

  auto rectangle = base_rectangle * 2;

  EXPECT_TRUE(rectangle == expected_rectangle);
}

TEST(RectTest, clamp) {
//  given:
  auto test_rect = Rect<int>(Point(-3, 3), Point(100, 100));

//  then:
  auto clapmed = test_rect.clamp({0, 1920}, {0, 1080});
  EXPECT_EQ(test_rect.clamp({0, 1920}, {0, 1080}), Rect<int>(Point(0, 3), Point(100, 100)));
  EXPECT_EQ(test_rect.clamp({0, 50}, {0, 1080}), Rect<int>(Point(0, 3), Point(50, 100)));
  EXPECT_EQ(test_rect.clamp({-10, 1920}, {0, 1080}), Rect<int>(Point(-3, 3), Point(100, 100)));

  EXPECT_EQ(test_rect.clamp({0, 1920}, {20, 1080}), Rect<int>(Point(0, 20), Point(100, 100)));
  EXPECT_EQ(test_rect.clamp({0, 1920}, {20, 80}), Rect<int>(Point(0, 20), Point(100, 80)));
}

template<typename T>
void test_rect_int_x1y1x2y2(Rect<T> rectangle, T x1, T y1, T x2, T y2) {
  EXPECT_EQ(rectangle.x1, x1);
  EXPECT_EQ(rectangle.y1, y1);
  EXPECT_EQ(rectangle.x2, x2);
  EXPECT_EQ(rectangle.y2, y2);
}

template<typename T>
void test_rect_int_point_wh(Rect<T> rectangle, Point<T> top_left, T w, T h) {
  ASSERT_TRUE(rectangle.top_left == top_left);
  EXPECT_EQ(rectangle.width, w);
  EXPECT_EQ(rectangle.height, h);
}

template<typename T>
void test_rect_int_point_point(Rect<T> rectangle, Point<T> top_left, Point<T> bottom_right) {
  EXPECT_TRUE(rectangle.top_left == top_left);
  EXPECT_TRUE(rectangle.bottom_right == bottom_right);
}

TEST(RectTest, shouldExpandAbsoluteBox) {
//  given
  auto params = ExpandParameters{0.03, 0.05, 0.4, 0.06};
  auto input_box = AbsoluteBox(Point(100, 100), Point(200, 200));

//  when
  auto expanded_box = input_box.expand(params);

//  then
  EXPECT_EQ(expanded_box.x1, 95); // 100 - (100 * 0.05)
  EXPECT_EQ(expanded_box.y1, 97); // 100 - (100 * 0.03)
  EXPECT_EQ(expanded_box.x2, 206); // 200 + (100 * 0.06)
  EXPECT_EQ(expanded_box.y2, 240); // 200 + (100 * 0.4)
}

TEST(RectTest, shouldShrinkAbsoluteBox) {
//  given
  auto params = ExpandParameters{-0.03, -0.05, -0.4, -0.06};
  auto input_box = AbsoluteBox(Point(100, 100), Point(200, 200));

//  when
  auto expanded_box = input_box.expand(params);

//  then
  EXPECT_EQ(expanded_box.x1, 105); // 100 + (100 * 0.05)
  EXPECT_EQ(expanded_box.y1, 103); // 100 + (100 * 0.03)
  EXPECT_EQ(expanded_box.x2, 194); // 200 - (100 * 0.06)
  EXPECT_EQ(expanded_box.y2, 160); // 200 - (100 * 0.4)

}

TEST(RectTest, shouldExpandRelativeBox) {
//  given
  auto params = ExpandParameters{0.03, 0.05, 0.4, 0.06};
  auto input_box = RelativeBox(Point(0.5f, 0.5f), Point(0.75f, 0.75f));

//  when
  auto expanded_box = input_box.expand(params);

//  then
  auto tolerance = 1e-3;
  EXPECT_NEAR(expanded_box.x1, 0.4875, tolerance); // 0.5 - (0.25 * 0.05)
  EXPECT_NEAR(expanded_box.y1, 0.4925, tolerance); // 0.5 - (0.25 * 0.03)
  EXPECT_NEAR(expanded_box.x2, 0.765, tolerance); // 0.75 + (0.25 * 0.06)
  EXPECT_NEAR(expanded_box.y2, 0.85, tolerance); // 0.75 + (0.25 * 0.4)
}

TEST(RectTest, shouldShrinkRelativeBox) {
//  given
  auto params = ExpandParameters{-0.03, -0.05, -0.4, -0.06};
  auto input_box = RelativeBox(Point(0.5f, 0.5f), Point(0.75f, 0.75f));

//  when
  auto expanded_box = input_box.expand(params);

//  then
  auto tolerance = 1e-3;
  EXPECT_NEAR(expanded_box.x1, 0.5125, tolerance); // 0.5 + (0.25 * 0.05)
  EXPECT_NEAR(expanded_box.y1, 0.5075, tolerance); // 0.5 + (0.25 * 0.03)
  EXPECT_NEAR(expanded_box.x2, 0.735, tolerance); // 0.75 - (0.25 * 0.06)
  EXPECT_NEAR(expanded_box.y2, 0.65, tolerance); // 0.75 - (0.25 * 0.4)
}

TEST(RectTest, CheckBoxMultiplyOperator) {
//  given
  auto input_box = RelativeBox(0.1f, 0.2f, 0.3f, 0.5f);
  auto resolution = Resolution(100, 200);

//  when
  auto rescaled_box = input_box * resolution;

  //  then
  EXPECT_EQ(rescaled_box, AbsoluteBox(10, 40, 30, 100));
}

}