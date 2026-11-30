#include "nct_core/geometry/primitives.hpp"
#include <fmt/format.h>
#include "nct_core/log.hpp"
namespace nct {

static constexpr float zone_area_intersection_threshold = 0.75f;

static bool detection_in_zone(const RelativeBox& detection_box, const MultiPolygon& multizones) {
  bool inside = multizones.point_in_polygons(detection_box.get_bottom_center());
  float detection_area = detection_box.get_area();

  if(inside)
    return true;

  auto intersection_result = multizones.intersects(detection_box);

  if(intersection_result.is_intersecting && intersection_result.intersection_area >= detection_area*zone_area_intersection_threshold)
    return true;

  return false;
}

}