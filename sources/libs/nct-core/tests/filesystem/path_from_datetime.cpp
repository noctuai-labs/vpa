#include <gtest/gtest.h>

#include <nct_core/utils/filesystem.hpp>

namespace nct {

struct TimestampTestParams {
  datetime::Timestamp timestamp;
  datetime::TimeResolution resolution;
  std::string expected;
};

class FilesystemPathFromTimestampTests : public testing::TestWithParam<TimestampTestParams> {

};

TEST_P(FilesystemPathFromTimestampTests, CheckPathFromTimestamp) {
// Given:
  const auto &params = GetParam();
// When:
  auto path = Filesystem::path_from_datetime(params.timestamp, params.resolution);
// Then:
  EXPECT_EQ(path, params.expected);
}

INSTANTIATE_TEST_SUITE_P(
    FilesystemPathTests,
    FilesystemPathFromTimestampTests,
    ::testing::Values(
        TimestampTestParams {
            datetime::from_iso_string("2023-03-03T01:03:23.123+00:00"),
            datetime::TimeResolution::SECONDS,
            "2023-03-03/01:03:23"
        },
        TimestampTestParams{
            datetime::from_iso_string("2023-12-03T01:03:23.123+00:00"),
            datetime::TimeResolution::SECONDS,
            "2023-12-03/01:03:23"
        },
        TimestampTestParams {
            datetime::from_iso_string("2023-03-13T01:03:23.123+00:00"),
            datetime::TimeResolution::SECONDS,
            "2023-03-13/01:03:23"
        },
        TimestampTestParams {
            datetime::from_iso_string("2023-03-03T21:03:23.123+00:00"),
            datetime::TimeResolution::SECONDS,
            "2023-03-03/21:03:23"
        },
        TimestampTestParams {
            datetime::from_iso_string("2023-03-03T21:03:03.123+00:00"),
            datetime::TimeResolution::SECONDS,
            "2023-03-03/21:03:03"
        },
        TimestampTestParams {
            datetime::from_iso_string("2023-03-03T21:03:03.123+03:00"),
            datetime::TimeResolution::SECONDS,
            "2023-03-03/18:03:03"
        },
        TimestampTestParams {
            datetime::from_iso_string("2023-03-03T21:03:03.123+03:30"),
            datetime::TimeResolution::SECONDS,
            "2023-03-03/17:33:03"
        },
        TimestampTestParams {
            datetime::from_iso_string("2023-03-03T01:03:23.123+00:00"),
            datetime::TimeResolution::MINUTES,
            "2023-03-03/01:03"
        },
        TimestampTestParams {
            datetime::from_iso_string("2023-03-03T01:03:23.123+00:00"),
            datetime::TimeResolution::HOURS,
            "2023-03-03/01"
        }
    ));
}