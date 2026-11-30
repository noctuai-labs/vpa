#include <gtest/gtest.h>
#include <vector>
#include <nct_core/geometry/primitives.hpp>
#include "../../nct-plugin-common/include/nct_plugin_common/tools/zone_interpreter.hpp"

namespace nct {

std::vector<RelativePoint> centered_polygon = {
                                                RelativePoint(0.4, 0.4),
                                                RelativePoint(0.6, 0.4),
                                                RelativePoint(0.6, 0.6),
                                                RelativePoint(0.4, 0.6)};
std::vector<RelativePoint> polygon_below_center = {
    RelativePoint(0.4, 0.7),
    RelativePoint(0.6, 0.7),
    RelativePoint(0.6, 0.9),
    RelativePoint(0.4, 0.9)};

std::vector<RelativePoint> real_case_exclusion_polygon = {
    RelativePoint(0.320175439119339,0.6219519376754761),
    RelativePoint(0.21929824352264404,0.8508205413818359),
    RelativePoint(0.5087719559669495,0.9028360843658447),
    RelativePoint(0.530701756477356,0.6323550939559937),
    RelativePoint(0.48245614767074585,0.5127192139625549),
    RelativePoint(0.38596490025520325,0.48671144247055054)
};

TEST(ZoneIntersectionLogicTests, AcceptsWhenBottomCenterIsInZone) {
  RelativeBox intersecting_box(RelativePoint(0.45, 0.1),RelativePoint(0.55,0.405));
  Polygon center_polygon(centered_polygon);
  MultiPolygon multizone;
  multizone.polygons.push_back(center_polygon);

  EXPECT_TRUE(detection_in_zone(intersecting_box,multizone));
}

TEST(ZoneIntersectionLogicTests, DiscardsWhenBotttomCenterNotInZoneAndIntersectionBelowThreshold){
  RelativeBox intersecting_box(RelativePoint(0.5, 0.5),RelativePoint(0.9,0.8));
  Polygon center_polygon(centered_polygon);
  MultiPolygon multizone;
  multizone.polygons.push_back(center_polygon);

  EXPECT_FALSE(detection_in_zone(intersecting_box,multizone));
}

TEST(ZoneIntersectionLogicTests, AcceptsWhenBotttomCenterNotInZoneAndIntersectionAboveThreshold){
  RelativeBox intersecting_box(RelativePoint(0.425, 0.425),RelativePoint(0.6,0.625));
  Polygon center_polygon(centered_polygon);
  MultiPolygon multizone;
  multizone.polygons.push_back(center_polygon);

  EXPECT_TRUE(detection_in_zone(intersecting_box,multizone));
}

TEST(ZoneIntersectionLogicTests, AcceptsWhenBotttomCenterNotInZoneAndIntersectionAboveThresholdWithTwoZones){
  RelativeBox intersecting_box(RelativePoint(0.415, 0.415),RelativePoint(0.575,0.915));
  Polygon center_polygon(centered_polygon);
  Polygon polygon_below(polygon_below_center);
  MultiPolygon multizone;
  multizone.polygons.push_back(center_polygon);
  multizone.polygons.push_back(polygon_below);

  EXPECT_TRUE(detection_in_zone(intersecting_box,multizone));
}

TEST(ZoneIntersectionLogicTests, RealExmapleExclusionTest){
  RelativeBox intersecting_box(RelativePoint(0.0442708320915699,0.43888887763023376), RelativePoint(0.4375,0.9092592597007751));
  Polygon real_polygon(real_case_exclusion_polygon);
  MultiPolygon multizone;
  multizone.polygons.push_back(real_polygon);

  EXPECT_FALSE(detection_in_zone(intersecting_box,multizone));
}


}