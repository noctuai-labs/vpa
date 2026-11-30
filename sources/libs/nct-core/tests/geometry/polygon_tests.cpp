#include <gtest/gtest.h>
#include <nct_core/geometry/primitives.hpp>

namespace nct {

std::vector<RelativePoint> basic_polygon_verts = {RelativePoint(0.1, 0.1),
                                             RelativePoint(0.8, 0.1),
                                             RelativePoint(0.8, 0.7),
                                             RelativePoint(0.1, 0.7)};

RelativePoint point_in_polygon_(0.5, 0.5);
RelativePoint point_outside_polygon_(0.85, 0.1);
RelativeBox intersecting_box(RelativePoint(0.3, 0.05),RelativePoint(0.8,0.9));
RelativeBox non_intersecting_box(RelativePoint(0.81, 0.3),RelativePoint (0.95,0.6));

TEST(CanPolygonCorrectlyIntersect, PolygonGeometryTests){
  Polygon basic_polygon(basic_polygon_verts);
  auto intersecting_result = basic_polygon.intersects(intersecting_box);
  auto non_intersecting_result = basic_polygon.intersects(non_intersecting_box);
  EXPECT_TRUE(intersecting_result.is_intersecting);
  EXPECT_FALSE(non_intersecting_result.is_intersecting);
}

TEST(CanCorrectlyFindPointsInside, PolygonGeometryTests){
  Polygon basic_polygon(basic_polygon_verts);

 EXPECT_TRUE(basic_polygon.point_in_polygon(point_in_polygon_));
 EXPECT_FALSE(basic_polygon.point_in_polygon(point_outside_polygon_));
}

}