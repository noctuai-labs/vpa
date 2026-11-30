#include <nct_core/ml/smoothing/score_filter.hpp>
#include <gtest/gtest.h>

namespace nct::ml {


class ExponentialSmoothing : public ::testing::Test {
 protected:
  const float TOLERANCE_FLOAT = .1E-6f;
};

TEST_F(ExponentialSmoothing, CheckInitDefaultValue) {
  // Given:
  auto filter = ExponentialFilter<float>(0.9f);

  // Then:
  EXPECT_EQ(filter.get_value(), 0.0f);
}

TEST_F(ExponentialSmoothing, CheckSingleSampleFromThesameValue) {
  // Given:
  auto filter = ExponentialFilter<float>(0.9f, 0.8f);

  // When:
  filter.add_sample(0.8f);

  // Then:
  EXPECT_NEAR(0.8f, filter.get_value(), TOLERANCE_FLOAT);
}

TEST_F(ExponentialSmoothing, CheckSingleSampleFrom0) {
  // Given:
  auto filter = ExponentialFilter<float>(0.8f, 0.0f);

  // When:
  filter.add_sample(0.8f);

  // Then:
  // 0.2f * 0.8f + 0.8f * 0.0f = 0.16f
  EXPECT_NEAR(0.16f, filter.get_value(), TOLERANCE_FLOAT);
}

TEST_F(ExponentialSmoothing, CheckMultipleSamples) {
  // Given:
  auto filter = ExponentialFilter<float>(0.9f, 0.9f);

  // When:
  filter.add_sample(0.8f);
  filter.add_sample(0.8f);

  // Then:
  //  0.1 * 0.8 + 0.9  * (0.1 * 0.8 + 0.9 * 0.9) = 0.881
  EXPECT_NEAR(0.881f, filter.get_value(), TOLERANCE_FLOAT);
}

TEST_F(ExponentialSmoothing, CheckInitSetValue) {
  // Given:
  auto filter = ExponentialFilter<float>(.8f, .4f);

  // Then:
  EXPECT_EQ(filter.get_value(), .4f);
}

TEST_F(ExponentialSmoothing, CheckInvalidWeight_Negative) {
  EXPECT_THROW(ExponentialFilter<float>(-1.0f), InvalidArgument);
}

TEST_F(ExponentialSmoothing, CheckInvalidWeight_GreaterThanOne) {
  EXPECT_THROW(ExponentialFilter<float>(3.0f), InvalidArgument);
}
}

