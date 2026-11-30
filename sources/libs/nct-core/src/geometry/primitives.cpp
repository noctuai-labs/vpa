#include "nct_core/geometry/primitives.hpp"
#include "nct_core/exceptions.hpp"
#include "nct_core/log.hpp"

#include <fmt/format.h>
#include <boost/algorithm/string.hpp>
#include <clipper2/clipper.h>

namespace nct {

namespace {
constexpr std::string_view LOG_TAG = "Geometry";
constexpr std::string_view POINTS_FIELD_NAME = "points";
}

static Clipper2Lib::PathD box_to_clipper_polygon(const RelativeBox &box) {
  Clipper2Lib::PathD polygon({Clipper2Lib::PointD(box.top_left.x, box.top_left.y),
                              Clipper2Lib::PointD(box.bottom_right.x, box.top_left.y),
                              Clipper2Lib::PointD(box.bottom_right.x, box.bottom_right.y),
                              Clipper2Lib::PointD(box.top_left.x, box.bottom_right.y)});
  return polygon;
}

Resolution::Resolution(const std::string &str) {
  std::vector<std::string> splitted;
  boost::split(splitted, str, boost::is_any_of("xX"));

  if (splitted.size() != 2) {
    throw InvalidArgument("Resolution string must be in format <width>x<height>");
  }

  try {
    width = std::stoi(splitted[0]);
    height = std::stoi(splitted[1]);
  } catch (const std::invalid_argument &) {
    Log::error(LOG_TAG, fmt::format("Cannot parse resolution from: {}. Invalid format", str));
    throw InvalidArgument("Invalid format for resolution");
  } catch (const std::out_of_range &) {
    Log::error(LOG_TAG, fmt::format("Cannot parse resolution from: {}. Invalid value", str));
    throw InvalidArgument("Invalid data for resolution");
  }
}

AbsoluteBox operator*(const RelativeBox &box, const Resolution &resolution) {
  auto frame_with = static_cast<float>(resolution.width);
  auto frame_height = static_cast<float>(resolution.height);

  return AbsoluteBox(static_cast<int>(box.x1 * frame_with), static_cast<int>(box.y1 * frame_height),
                     static_cast<int>(box.x2 * frame_with), static_cast<int>(box.y2 * frame_height));
}

RelativeBox operator/(const AbsoluteBox &box, const Resolution &resolution) {
  auto frame_with = static_cast<float>(resolution.width);
  auto frame_height = static_cast<float>(resolution.height);

  return RelativeBox(box.x1 / frame_with, box.y1 / frame_height, box.x2 / frame_with, box.y2 / frame_height);
}

AbsolutePoint operator*(const RelativePoint &point, const Resolution &resolution) {
  return AbsolutePoint(static_cast<int>(point.x * resolution.width), static_cast<int>(point.y * resolution.height));
}

RelativePoint operator/(const AbsolutePoint &point, const Resolution &resolution) {
  return RelativePoint(static_cast<float>(point.x) / resolution.width, static_cast<float>(point.y) / resolution.height);
}

ConstRatioROIRect::ConstRatioROIRect(const RelativePoint &tl_corner, const RelativePoint &br_corner, float aspect_ratio,
                                     float ratio_tolerance)
    : Rect(tl_corner, br_corner), ratio_tolerance_(ratio_tolerance), desired_aspect_ratio_(aspect_ratio) {
  if (!is_valid()) throw InvalidArgument("Invalid ROI rectangle!");
}

bool ConstRatioROIRect::is_valid() const { return are_values_within_limits() && is_aspect_ratio_valid(); }

bool ConstRatioROIRect::are_values_within_limits() const noexcept {
  if (top_left.x >= 0.f && top_left.x <= 1.0f && top_left.x < bottom_right.x && top_left.y >= 0.f &&
      top_left.y <= 1.0f && top_left.y < bottom_right.y && bottom_right.x >= 0 && bottom_right.x <= 1.0f &&
      bottom_right.y >= 0 && bottom_right.y <= 1.0f)
    return true;
  else
    return false;
}

bool ConstRatioROIRect::is_aspect_ratio_valid() const noexcept {
  return float_epsilon_equality(width / height, desired_aspect_ratio_);
}

bool ConstRatioROIRect::is_full_screen() const noexcept {
  return float_epsilon_equality(width, 1.0f) && float_epsilon_equality(height, 1.0f);
}

Polygon::Polygon(const std::vector<RelativePoint> &vertices) {
  polygon_.reserve(vertices.size());
  for (const auto &vert : vertices) {
    polygon_.push_back(Clipper2Lib::PointD(vert.x, vert.y));
  }
}

std::vector<RelativePoint> Polygon::get_verts() const {
  std::vector<RelativePoint> verts;
  verts.reserve(polygon_.size());

  for (const auto &vert : polygon_) {
    verts.push_back(RelativePoint(vert.x, vert.y));
  }
  return verts;
}

bool Polygon::is_valid() const {
  // Jeśli OŚ Y działa jak w libkach graficznych czyli rośnie w DÓŁ to polygon zorientowany Clockwise zwróci tutaj true
  return Clipper2Lib::IsPositive(polygon_);
}

PolygonIntersectionResult Polygon::intersects(const RelativeBox &box) const {
  PolygonIntersectionResult result{false, 0.0f};
  auto polygonized_box = box_to_clipper_polygon(box);
  Clipper2Lib::PathsD subject, clip;
  subject.push_back(polygonized_box);
  clip.push_back(polygon_);
  auto intersection = Clipper2Lib::Intersect(subject, clip, Clipper2Lib::FillRule::NonZero);
  if (!intersection.empty()) {
    result.is_intersecting = true;
    result.intersection_area = Clipper2Lib::Area(intersection);
  }
  return result;
}

bool Polygon::point_in_polygon(const RelativePoint &point) const {
  auto result = Clipper2Lib::PointInPolygon(Clipper2Lib::PointD(point.x, point.y), polygon_);
  return Clipper2Lib::PointInPolygonResult::IsOutside != result;
}

bool MultiPolygon::is_valid() const {
  bool valid = true;
  for (const auto &polygon : polygons) {
    valid &= polygon.is_valid();
  }
  return valid;
}
PolygonIntersectionResult MultiPolygon::intersects(const RelativeBox &box) const {
  PolygonIntersectionResult intersection_result{false, 0.0f};

  for (const auto &polygon : polygons) {
    auto result = polygon.intersects(box);
    if (result.is_intersecting) {
      intersection_result.is_intersecting = true;
      intersection_result.intersection_area += result.intersection_area;
    }
  }
  return intersection_result;
}
bool MultiPolygon::point_in_polygons(const RelativePoint &point) const {
  for (const auto &polygon : polygons) {
    if (polygon.point_in_polygon(point)) {
      return true;
    }
  }
  return false;
}

Resolution ResolutionSerializer::from_json(const nlohmann::json &json) const {
  return Resolution(json["width"], json["height"]);
}

nlohmann::json ResolutionSerializer::to_json(const Resolution &object) const {
  auto json = nlohmann::json();
  json["width"] = object.width;
  json["height"] = object.height;
  return json;
}

nlohmann::json PolygonSerializer::to_json(const Polygon &item) const {
  auto json_array = nlohmann::json::array();

  for (const auto &point : item.get_verts()) {
    auto vertex = nlohmann::json::array();
    vertex.push_back(point.x);
    vertex.push_back(point.y);
    json_array.push_back(vertex);
  }

  return json_array;
}

Polygon PolygonSerializer::from_json(const nlohmann::json &json_object) const {
  std::vector<RelativePoint> vertices;
  if (json_object.size() > MAX_ALLOWED_POLYGON_SIZE) {
    throw nct::InvalidArgument("Polygon exceeded maximum allowed vertex size!");
  }
  vertices.reserve(json_object.size());
  for (auto vertex_idx = 0; vertex_idx < json_object.size(); vertex_idx++) {
    const auto &point = json_object.at(vertex_idx);
    vertices.push_back(RelativePoint(point.at(0), point.at(1)));
  }

  return Polygon(vertices);
}

nlohmann::json MultiPolygonSerializer::to_json(const MultiPolygon &item) const {
  auto polygon_array = nlohmann::json::array();
  const auto polygon_count = item.polygons.size();
  for (auto polygon_idx = 0; polygon_idx < polygon_count; polygon_idx++) {
    const auto &polygon = item.polygons.at(polygon_idx);
    auto vertex_array = polygon_serializer_.to_json(polygon);
    polygon_array.push_back(vertex_array);
  }
  return polygon_array;
}

MultiPolygon MultiPolygonSerializer::from_json(const nlohmann::json &json_object) const {
  MultiPolygon multi_polygon_;
  const auto polygon_count = json_object.size();
  multi_polygon_.polygons.reserve(polygon_count);
  for (auto polygon_idx = 0; polygon_idx < polygon_count; polygon_idx++) {
    const auto &vertex_array = json_object.at(polygon_idx);
    const auto &polygon = polygon_serializer_.from_json(vertex_array);
    multi_polygon_.polygons.push_back(polygon);
  }
  return multi_polygon_;
}

///

nlohmann::json PolygonSerializerV2::to_json(const Polygon &item) const {
  auto json_array = nlohmann::json::array();

  for (const auto &point : item.get_verts()) {
    json_array.push_back(point_serializer_.to_json(point));
  }

  return json_array;
}

Polygon PolygonSerializerV2::from_json(const nlohmann::json &json_object) const {
  std::vector<RelativePoint> vertices;
  if (json_object.size() > MAX_ALLOWED_POLYGON_SIZE) {
    throw nct::InvalidArgument("Polygon exceeded maximum allowed vertex size!");
  }
  vertices.reserve(json_object.size());
  for (auto point_idx = 0; point_idx < json_object.size(); ++point_idx) {
    const auto &json_point = json_object.at(point_idx);
    vertices.push_back(point_serializer_.from_json(json_point));
  }

  return Polygon(vertices);
}

nlohmann::json MultiPolygonSerializerV2::to_json(const MultiPolygon &item) const {
  auto polygon_array = nlohmann::json::array();
  const auto polygon_count = item.polygons.size();
  for (auto polygon_idx = 0; polygon_idx < polygon_count; polygon_idx++) {
    auto json_polygon = nlohmann::json();
    const auto &polygon = item.polygons.at(polygon_idx);
    json_polygon[POINTS_FIELD_NAME] = polygon_serializer_.to_json(polygon);
    polygon_array.push_back(json_polygon);
  }
  return polygon_array;
}

MultiPolygon MultiPolygonSerializerV2::from_json(const nlohmann::json &json_object) const {
  MultiPolygon multi_polygon_;
  const auto polygon_count = json_object.size();
  multi_polygon_.polygons.reserve(polygon_count);
  for (auto polygon_idx = 0; polygon_idx < polygon_count; ++polygon_idx) {
    const auto &json_points = json_object.at(polygon_idx);
    const auto &polygon = polygon_serializer_.from_json(json_points[POINTS_FIELD_NAME]);
    multi_polygon_.polygons.push_back(polygon);
  }
  return multi_polygon_;
}

}
