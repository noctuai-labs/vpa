#pragma once

#include <cstdint>
#include <algorithm>
#include <ostream>
#include <vector>
#include <array>
#include <fmt/format.h>
#include "nct_core/common.hpp"
#include "nct_core/serialization.hpp"

#include <clipper2/clipper.h>

namespace nct {
/**
 * Unified point representation in Noctuai project
 * @tparam T Any numeric datatype
 */
template <typename T>
class Point {
 public:
  T x = 0;
  T y = 0;

  Point() = default;
  explicit Point(const T x, const T y)
      : x(x),
        y(y){

        };

  explicit Point(std::initializer_list<int> list) {
    if (list.size() > 1) {
      x = *list.begin();
      y = *list.begin() + 1;
    } else if (list.size() == 1) {
      x = *list.begin();
    }
  }

  Point(const Point<T> &other) : x(other.x), y(other.y) {}

  virtual ~Point() = default;

  Point<T> operator+(const Point<T> &other) const { return Point<T>(x + other.x, y + other.y); }

  bool operator==(const Point<T> &other) const { return x == other.x && y == other.y; }

  Point<T> &operator=(Point<T> &&other) noexcept {
    x = other.x;
    y = other.y;
    return *this;
  }

  Point<T> &operator=(const Point<T> &other) noexcept {
    x = other.x;
    y = other.y;
    return *this;
  }

  friend std::ostream &operator<<(std::ostream &os, const Point &point) {
    os << "{x: " << point.x << " y: " << point.y << "}";
    return os;
  }
};

using AbsolutePoint = Point<int>;
using RelativePoint = Point<float>;

/**
 * Used for Rect<T> expand method.
 */
struct ExpandParameters {
  float top = 0.0f;
  float left = 0.0f;
  float bottom = 0.0f;
  float right = 0.0f;

  ExpandParameters() : top(0.0f), left(0.0f), bottom(0.0f), right(0.0f){};

  ExpandParameters(float top, float left, float bottom, float right)
      : top(top), left(left), bottom(bottom), right(right){};
};

/**
 * Basic unified Rectangle representation
 * @tparam T any numeric primitive
 */
template <typename T>
class Rect {
 public:
  Point<T> top_left;
  Point<T> bottom_right;
  T width = 0;
  T height = 0;
  T x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  T area = 0;

  Rect() = default;
  explicit Rect(Point<T> top_left, Point<T> bottom_right)
      : top_left(top_left),
        bottom_right(bottom_right),
        x1(top_left.x),
        x2(bottom_right.x),
        y1(top_left.y),
        y2(bottom_right.y),
        width(bottom_right.x - top_left.x),
        height(bottom_right.y - top_left.y),
        area(width * height) {}

  explicit Rect(Point<T> top_left, T width, T height)
      : top_left(top_left),
        bottom_right(Point<T>(top_left.x + width, top_left.y + height)),
        x1(top_left.x),
        x2(top_left.x + width),
        y1(top_left.y),
        y2(top_left.y + height),
        width(width),
        height(height),
        area(width * height) {}

  explicit Rect(T x1, T y1, T x2, T y2)
      : top_left(Point<T>(x1, y1)),
        bottom_right(Point<T>(x2, y2)),
        x1(x1),
        x2(x2),
        y1(y1),
        y2(y2),
        width(x2 - x1),
        height(y2 - y1),
        area(width * height) {}

  Point<T> get_center_point() const { return Point<T>(top_left.x + width / 2, top_left.y + height / 2); }

  Point<T> get_bottom_center() const { return Point<T>(top_left.x + width / 2, bottom_right.y); }

  Rect<T> move_to_top_left(const Point<T> new_top_left) { return Rect<T>(new_top_left, width, height); }

  Rect<T> operator*(const T scale_ratio) const { return Rect<T>(top_left, width * scale_ratio, height * scale_ratio); }

  Rect<T> rescale(const float width_scale_ratio, const float height_scale_ratio) const {
    return Rect<T>(x1 * width_scale_ratio, y1 * height_scale_ratio, x2 * width_scale_ratio, y2 * height_scale_ratio);
  }

  bool operator==(const Rect<T> &other) const {
    return (top_left == other.top_left) && (bottom_right == other.bottom_right);
  }

  float get_area() const { return width * height; }

  bool is_inside(const Point<T> &absolute_coordinates) const {
    return absolute_coordinates.x >= x1 && absolute_coordinates.x <= x2 && absolute_coordinates.y >= y1 &&
           absolute_coordinates.y <= y2;
  }

  Rect<T> clamp(const Range<T> &x_range, const Range<T> &y_range) {
    return Rect(std::max(x_range.lower, x1), std::max(y_range.lower, y1), std::min(x_range.upper, x2),
                std::min(y_range.upper, y2));
  }

  [[nodiscard]] Rect<T> expand(const ExpandParameters &params) const {
    auto box_width = bottom_right.x - top_left.x;
    auto box_height = bottom_right.y - top_left.y;

    auto new_top = top_left.y - static_cast<T>(box_height * params.top);
    auto new_left = top_left.x - static_cast<T>(box_width * params.left);
    auto new_bottom = bottom_right.y + static_cast<T>(box_height * params.bottom);
    auto new_right = bottom_right.x + static_cast<T>(box_width * params.right);

    return Rect(Point(new_left, new_top), Point(new_right, new_bottom));
  }

  template <typename T2>
  Rect<T2> convert() const {
    return Rect<T2>(static_cast<T2>(x1), static_cast<T2>(y1), static_cast<T2>(x2), static_cast<T2>(y2));
  }

  static float intersection_area(const Rect<T> &rect1, const Rect<T> &rect2) {
    auto dx = std::max(std::min(rect1.x2, rect2.x2) - std::max(rect1.x1, rect2.x1), static_cast<T>(0));
    auto dy = std::max(std::min(rect1.y2, rect2.y2) - std::max(rect1.y1, rect2.y1), static_cast<T>(0));

    return dx * dy;
  }

  static float union_area(const Rect<T> &rect1, const Rect<T> &rect2) {
    return rect1.area + rect2.area - intersection_area(rect1, rect2);
  }

  static float iou(const Rect<T> &rect1, const Rect<T> &rect2) {
    return intersection_area(rect1, rect2) / static_cast<float>(union_area(rect1, rect2));
  }

  static T max_diff(const Rect<T> &r1, const Rect<T> &r2) {
    auto x_max = std::max(std::abs(r1.x1 - r2.x1), std::abs(r1.x2 - r2.x2));
    auto y_max = std::max(std::abs(r1.y1 - r2.y1), std::abs(r1.y2 - r2.y2));

    return std::max(x_max, y_max);
  }

  friend std::ostream &operator<<(std::ostream &os, const Rect &rect) {
    os << "x1: " << rect.x1 << " y1: " << rect.y1 << " x2: " << rect.x2 << " y2: " << rect.y2;
    return os;
  }
};

using RelativeBox = Rect<float>;
using AbsoluteBox = Rect<int>;

/**
 * The resolution of any image.
 * @tparam T any numeric primitive
 */
class Resolution {
 public:
  int width;
  int height;

  Resolution() : width(0), height(0){};
  explicit Resolution(const std::string &str);

  explicit Resolution(const int width, const int height) noexcept : width(width), height(height) {}

  Resolution operator*(const float scale_ratio) const {
    return Resolution(static_cast<int>(static_cast<float>(width) * scale_ratio),
                      static_cast<int>(static_cast<float>(height) * scale_ratio));
  }

  bool operator==(const Resolution &other) const { return width == other.width && height == other.height; }

  bool is_inside(const Resolution &other) const { return other.width < width && other.height < height; }
};

AbsoluteBox operator*(const RelativeBox &box, const Resolution &resolution);
RelativeBox operator/(const AbsoluteBox &box, const Resolution &resolution);
AbsolutePoint operator*(const RelativePoint &point, const Resolution &resolution);
RelativePoint operator/(const AbsolutePoint &point, const Resolution &resolution);

static RelativeBox absolute_to_relative_box(const AbsoluteBox &absolute_box, const Resolution &resolution) {
  RelativePoint top_left, bottom_right;
  top_left.x = (float)absolute_box.top_left.x / (float)resolution.width;
  top_left.y = (float)absolute_box.top_left.y / (float)resolution.height;
  bottom_right.x = (float)absolute_box.bottom_right.x / (float)resolution.width;
  bottom_right.y = (float)absolute_box.bottom_right.y / (float)resolution.height;
  return RelativeBox(top_left, bottom_right);
}

struct ConstRatioROIRect : public RelativeBox {
 public:
  ConstRatioROIRect(const RelativePoint &tl_corner = RelativePoint(),
                    const RelativePoint &br_corner = RelativePoint(1.0, 1.0), float aspect_ratio = 1.0f,
                    float ratio_tolerance = 0.001f);
  ConstRatioROIRect(const ConstRatioROIRect &) = default;

  bool is_full_screen() const noexcept;

 private:
  float ratio_tolerance_;
  float desired_aspect_ratio_;
  bool float_epsilon_equality(float first, float second) const noexcept {
    return std::abs(second - first) < ratio_tolerance_;
  }

  bool is_valid() const;
  bool are_values_within_limits() const noexcept;
  bool is_aspect_ratio_valid() const noexcept;
};

struct PolygonIntersectionResult {
  PolygonIntersectionResult() = default;
  PolygonIntersectionResult(bool is_intersecting, float intersection_area)
      : is_intersecting(is_intersecting), intersection_area(intersection_area){};
  bool is_intersecting;
  float intersection_area;
};

class Polygon {
 public:
  explicit Polygon(const std::vector<RelativePoint> &vertices);

  PolygonIntersectionResult intersects(const RelativeBox &box) const;
  bool point_in_polygon(const RelativePoint &point) const;
  bool is_valid() const;
  std::vector<RelativePoint> get_verts() const;
  auto begin() const { return polygon_.begin(); }
  auto end() const { return polygon_.end(); }

  bool operator==(const Polygon &rhs) const { return polygon_ == rhs.polygon_; }
  bool operator!=(const Polygon &rhs) const { return !(rhs == *this); }

 private:
  Clipper2Lib::PathD polygon_;
};

class MultiPolygon {
 public:
  explicit MultiPolygon() = default;
  explicit MultiPolygon(const std::vector<Polygon> &polygons_) : polygons(polygons_) {}

  PolygonIntersectionResult intersects(const RelativeBox &box) const;
  bool point_in_polygons(const RelativePoint &point) const;
  bool is_valid() const;
  std::vector<Polygon> polygons;

  bool operator==(const MultiPolygon &rhs) const { return polygons == rhs.polygons; }

  bool operator!=(const MultiPolygon &rhs) const { return !(rhs == *this); }
};

class ResolutionSerializer : public Serializer<Resolution> {
 public:
  Resolution from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const Resolution &object) const override;
};

template <typename T>
class PointSerializer : public Serializer<T> {
 public:
  T from_json(const nlohmann::json &json) const override { return T(json.at(X_FIELD_NAME), json.at(Y_FIELD_NAME)); }
  nlohmann::json to_json(const T &object) const override {
    auto json = nlohmann::json();
    json[X_FIELD_NAME] = object.x;
    json[Y_FIELD_NAME] = object.y;
    return json;
  }

 private:
  constexpr static std::string_view X_FIELD_NAME = "x";
  constexpr static std::string_view Y_FIELD_NAME = "y";
};

using AbsolutePointSerializer = PointSerializer<AbsolutePoint>;
using RelativePointSerializer = PointSerializer<RelativePoint>;

template <typename T1, typename T2>
class BoxSerializer : public Serializer<T1> {
 public:
  T1 from_json(const nlohmann::json &json) const override {
    const auto top_left = point_serializer_.from_json(json.at(TOP_LEFT_FIELD_NAME));
    const auto bottom_right = point_serializer_.from_json(json.at(BOTTOM_RIGHT_FIELD_NAME));

    return T1(top_left, bottom_right);
  }
  nlohmann::json to_json(const T1 &object) const override {
    auto json = nlohmann::json();
    json[TOP_LEFT_FIELD_NAME] = point_serializer_.to_json(object.top_left);
    json[BOTTOM_RIGHT_FIELD_NAME] = point_serializer_.to_json(object.bottom_right);
    return json;
  }

 private:
  constexpr static std::string_view BOTTOM_RIGHT_FIELD_NAME = "bottomRight";
  constexpr static std::string_view TOP_LEFT_FIELD_NAME = "topLeft";
  T2 point_serializer_;
};

using AbsoluteBoxSerializer = BoxSerializer<AbsoluteBox, AbsolutePointSerializer>;
using RelativeBoxSerializer = BoxSerializer<RelativeBox, RelativePointSerializer>;

constexpr uint8_t MAX_ALLOWED_POLYGON_SIZE = 14;

class ROIRectSerializer : public Serializer<ConstRatioROIRect> {
 public:
  nlohmann::json to_json(const ConstRatioROIRect &item) const override {
    auto json = nlohmann::json::object();
    auto top_left_array = nlohmann::json::array();
    auto bottom_right_array = nlohmann::json::array();

    top_left_array.push_back(item.top_left.x);
    top_left_array.push_back(item.top_left.y);

    bottom_right_array.push_back(item.bottom_right.x);
    bottom_right_array.push_back(item.bottom_right.y);

    json[TOP_LEFT_NAME] = top_left_array;
    json[BOTTOM_RIGHT_NAME] = bottom_right_array;
    return json;
  }

  ConstRatioROIRect from_json(const nlohmann::json &json_object) const override {
    auto top_left_array = json_object.at(TOP_LEFT_NAME);
    auto bottom_right_array = json_object.at(BOTTOM_RIGHT_NAME);
    RelativePoint top_left(top_left_array.at(0), top_left_array.at(1));
    RelativePoint bottom_right(bottom_right_array.at(0), bottom_right_array.at(1));
    return ConstRatioROIRect(top_left, bottom_right);
  }

 private:
  static constexpr std::string_view TOP_LEFT_NAME = "topLeft";
  static constexpr std::string_view BOTTOM_RIGHT_NAME = "bottomRight";
};

class PolygonSerializer : public Serializer<Polygon> {
 public:
  nlohmann::json to_json(const Polygon &item) const override;
  Polygon from_json(const nlohmann::json &json_object) const override;
};

class MultiPolygonSerializer : public Serializer<MultiPolygon> {
 public:
  nlohmann::json to_json(const MultiPolygon &item) const override;
  MultiPolygon from_json(const nlohmann::json &json_object) const override;

 private:
  PolygonSerializer polygon_serializer_;
};

// TODO: PolygonSerializerV2 and MultiPolygonSerializerV2 should replace PolygonSerializerV2 and
// MultiPolygonSerializerV2 at all, because they handle more readable json files
// currently just IntruderDetectionSettings uses V2 versions
class PolygonSerializerV2 : public Serializer<Polygon> {
 public:
  nlohmann::json to_json(const Polygon &item) const override;
  Polygon from_json(const nlohmann::json &json_object) const override;

 private:
  RelativePointSerializer point_serializer_;
};

class MultiPolygonSerializerV2 : public Serializer<MultiPolygon> {
 public:
  nlohmann::json to_json(const MultiPolygon &item) const override;
  MultiPolygon from_json(const nlohmann::json &json_object) const override;

 private:
  PolygonSerializerV2 polygon_serializer_;
};

}

namespace fmt {
template <typename T>
struct formatter<nct::Rect<T>> {
  template <typename ParseContext>
  constexpr auto parse(ParseContext &ctx) {
    return ctx.begin();
  }

  template <typename FormatContext>
  auto format(nct::Rect<T> const &rect, FormatContext &ctx) {
    return format_to(ctx.out(), "(x1={} , y1={}) ; (x2={} , y2={})", rect.x1, rect.y1, rect.x2, rect.y2);
  }
};
}