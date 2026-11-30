#include <gtest/gtest.h>
#include <nct_core/time.hpp>
#include <nct_core/log.hpp>
#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct {

const std::string ZONE_NAME = "Europe/Warsaw";

class TimeTests : public ::testing::Test {};

TEST_F(TimeTests, CheckCreationFromMS) {
  auto milliseconds = 1655480128238ULL;  // Fri Jun 17 2022 15:35:28 UTC

  auto timestamp = datetime::from_unix_timestamp_ms(milliseconds);

  EXPECT_EQ(datetime::to_string(timestamp, ZONE_NAME), "2022-06-17T17:35:28.238+02:00");
}

TEST_F(TimeTests, CheckCreationFromUS) {
  auto seconds = 1655480128ULL;  // Fri Jun 17 2022 15:35:28 UTC

  auto timestamp = datetime::from_unix_timestamp_seconds(seconds);

  EXPECT_EQ(datetime::to_string(timestamp, ZONE_NAME), "2022-06-17T17:35:28.000+02:00");
}

TEST_F(TimeTests, CheckSerializationFromISOSeconds) {
  EXPECT_EQ(datetime::from_iso_string("2022-06-17T15:35:28.000+00:00"),
            datetime::from_unix_timestamp_ms(1655480128000ULL));
}

TEST_F(TimeTests, CheckSerializationFromISOSecondsWithFraction) {
  EXPECT_EQ(datetime::from_iso_string("2022-06-17T15:35:28.238+00:00"),
            datetime::from_unix_timestamp_ms(1655480128238ULL));
}

TEST_F(TimeTests, CheckSerializationFromISOTimeZonePositiveOffset) {
  EXPECT_EQ(datetime::from_iso_string("2022-06-17T17:35:28.000+02:00"),
            datetime::from_unix_timestamp_ms(1655480128000ULL));
}

TEST_F(TimeTests, CheckSerializationFromISOTimeZoneNegativeOffset) {
  EXPECT_EQ(datetime::from_iso_string("2022-06-17T08:35:28.000-07:00"),
            datetime::from_unix_timestamp_ms(1655480128000ULL));
}

TEST_F(TimeTests, CheckAddingSeconds) {
  auto seconds = 1655480128ULL;  // Fri Jun 17 2022 15:35:28 UTC

  auto timestamp = datetime::from_unix_timestamp_seconds(seconds);
  auto timestamp2 = timestamp + datetime::Seconds(10);

  EXPECT_EQ(datetime::to_string(timestamp2, ZONE_NAME), "2022-06-17T17:35:38.000+02:00");
}

TEST_F(TimeTests, CheckGreaterOperator) {
  auto t0 = datetime::from_unix_timestamp_seconds(1655480128ULL);
  auto t1 = datetime::from_unix_timestamp_seconds(1655480138ULL);  // t0 + 10s

  EXPECT_EQ(t1 - t0, datetime::Seconds(10));
  EXPECT_TRUE((t1 - t0) > datetime::Seconds(5));
  EXPECT_TRUE((t1 - t0) < datetime::Seconds(15));
}

class TimeSerializationTests : public testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(TimeSerializationTests, CheckTimestampSerialization) {
  // given:
  auto milliseconds = 1655480128238ULL;  // Fri Jun 17 2022 15:35:28 UTC
  auto timestamp = datetime::from_unix_timestamp_ms(milliseconds);
  auto serializer = datetime::TimestampSerializer();

  auto json_string = Filesystem::read_string(path_resolver_.resolve("serialization/timestamp.json"));
  //   when:
  auto serialized_timestamp = serializer.to_json_string(timestamp);
  auto deserialized_timestamp = serializer.from_json_string(json_string);

  //  then:
  EXPECT_EQ(deserialized_timestamp, timestamp);
  EXPECT_EQ(serialized_timestamp, json_string);
}
}