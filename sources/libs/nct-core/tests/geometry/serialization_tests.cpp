#include <gtest/gtest.h>
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct {

class GeometryPrimitivesSerializationTests : public testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(GeometryPrimitivesSerializationTests, ChekAbsolutePointSerialization) {
  //  given:
  auto point = AbsolutePoint(10, 20);
  AbsolutePointSerializer serializer;
  auto json_string = Filesystem::read_string(path_resolver_.resolve("serialization/geometry/absolute_point.json"));

  //  when:
  auto serialized_json = serializer.to_json(point);
  auto deserialized_point = serializer.from_json_string(json_string);

  //  then:
  EXPECT_EQ(serialized_json, nlohmann::json::parse(json_string));
  EXPECT_EQ(point, deserialized_point);
}

TEST_F(GeometryPrimitivesSerializationTests, ChekRelativePointSerialization) {
  //  given:
  auto point = RelativePoint(0.5f, 1.0f);
  RelativePointSerializer serializer;
  auto json_string = Filesystem::read_string(path_resolver_.resolve("serialization/geometry/relative_point.json"));

  //  when:
  auto serialized_json = serializer.to_json(point);
  auto deserialized_point = serializer.from_json_string(json_string);

  //  then:
  EXPECT_EQ(serialized_json, nlohmann::json::parse(json_string));
  EXPECT_EQ(point, deserialized_point);
}

TEST_F(GeometryPrimitivesSerializationTests, ChekAbsoluteBoxSerialization) {
  //  given:
  auto box = AbsoluteBox(15, 20, 30, 50);
  AbsoluteBoxSerializer serializer;
  auto json_string = Filesystem::read_string(path_resolver_.resolve("serialization/geometry/absolute_box.json"));

  //  when:
  auto serialized_json = serializer.to_json(box);
  auto deserialized_box = serializer.from_json_string(json_string);

  //  then:
  EXPECT_EQ(serialized_json, nlohmann::json::parse(json_string));
  EXPECT_EQ(box, deserialized_box);
}

TEST_F(GeometryPrimitivesSerializationTests, ChekRelativeBoxSerialization) {
  //  given:
  auto box = RelativeBox(0.5f, 1.0f, 1.0f, 1.0f);
  RelativeBoxSerializer serializer;
  auto json_string = Filesystem::read_string(path_resolver_.resolve("serialization/geometry/relative_box.json"));

  //  when:
  auto serialized_json = serializer.to_json(box);
  auto deserialized_box = serializer.from_json_string(json_string);

  //  then:
  EXPECT_EQ(serialized_json, nlohmann::json::parse(json_string));
  EXPECT_EQ(box, deserialized_box);
}

TEST_F(GeometryPrimitivesSerializationTests, ChekResolutionSerialization) {
  //  given:
  auto resolution = Resolution(1920, 1080);
  ResolutionSerializer serializer;
  auto json_string = Filesystem::read_string(path_resolver_.resolve("serialization/geometry/resolution.json"));

  //  when:
  auto serialized_json = serializer.to_json(resolution);
  auto deserialized_resolution = serializer.from_json_string(json_string);

  //  then:
  EXPECT_EQ(serialized_json, nlohmann::json::parse(json_string));
  EXPECT_EQ(resolution, deserialized_resolution);
}

TEST_F(GeometryPrimitivesSerializationTests, ChekPolygonSerializationV2) {
  //  given:
  Polygon unit({RelativePoint(0.0, 0.5), RelativePoint(0.5, 1.0), RelativePoint(1.0, 0.5)});
  PolygonSerializerV2 serializer;
  auto json_string = Filesystem::read_string(path_resolver_.resolve("serialization/geometry/polygon.json"));

  //  when:
  auto serialized_json = serializer.to_json(unit);
  auto deserialized_resolution = serializer.from_json_string(json_string);

  //  then:
  EXPECT_EQ(serialized_json, nlohmann::json::parse(json_string));
  EXPECT_EQ(unit, deserialized_resolution);
}

TEST_F(GeometryPrimitivesSerializationTests, ChekMultiPolygonSerializationV2) {
  //  given:
  MultiPolygon unit({Polygon({RelativePoint(0.0, 0.0), RelativePoint(0.0, 0.0), RelativePoint(0.0, 0.0)}),
                     Polygon({RelativePoint(1.0, 1.0), RelativePoint(1.0, 1.0)}),
                     Polygon({RelativePoint(0.5, 0.5), RelativePoint(0.5, 0.5), RelativePoint(0.5, 0.5)}),
                     Polygon({RelativePoint(0.25, 0.25), RelativePoint(0.25, 0.25), RelativePoint(0.25, 0.25),
                              RelativePoint(0.25, 0.25)})});
  MultiPolygonSerializerV2 serializer;
  auto json_string = Filesystem::read_string(path_resolver_.resolve("serialization/geometry/multipolygon.json"));

  //  when:
  auto serialized_json = serializer.to_json(unit);
  auto deserialized_resolution = serializer.from_json_string(json_string);

  //  then:
  EXPECT_EQ(serialized_json, nlohmann::json::parse(json_string));
  EXPECT_EQ(unit, deserialized_resolution);
}

}