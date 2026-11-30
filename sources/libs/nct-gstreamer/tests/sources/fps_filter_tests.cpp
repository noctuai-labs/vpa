#include <gtest/gtest.h>
#include "nct_gstreamer/sources/src_fps.hpp"

namespace nct::gstreamer {

constexpr GstClockTime to_nanoseconds(float ms) { return ms * 1000000ULL; }

struct FilterTestParams {
  float desired_fps;

  std::vector<GstClockTime> pts_history;
  GstClockTime test_pts;
  bool expected;
};

class FPSFilterTests : public testing::TestWithParam<FilterTestParams> {};

TEST_P(FPSFilterTests, CheckShouldPassFrame) {
  const auto& params = GetParam();
  auto filter = StreamFPSFilter(params.desired_fps);

  for (auto& pts : params.pts_history) {
    filter.set_next_pts_from_current(pts);
  }

  EXPECT_EQ(filter.should_pass_pts(params.test_pts), params.expected);
}

INSTANTIATE_TEST_SUITE_P(
    FPSFilterTests, FPSFilterTests,
    testing::Values(FilterTestParams{10.0, {}, to_nanoseconds(1), true},
                    FilterTestParams{10.0, {}, to_nanoseconds(150), true},
                    FilterTestParams{10.0, {to_nanoseconds(150)}, to_nanoseconds(175), false},
                    FilterTestParams{60.0, {to_nanoseconds(150)}, to_nanoseconds(175), true},
                    FilterTestParams{10.0, {to_nanoseconds(100), to_nanoseconds(200)}, to_nanoseconds(175), false}));

}