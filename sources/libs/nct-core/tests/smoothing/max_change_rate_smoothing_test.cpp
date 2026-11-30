#include <gtest/gtest.h>
#include <nct_core/ml/smoothing/score_filter.hpp>

namespace nct::ml {

class MaxChangeRateFilterTests : public ::testing::Test {
 protected:
  MaxChangeRateFilterSettings settings_ = MaxChangeRateFilterSettings{datetime::Milliseconds(1000)};

  datetime::Timestamp t0 = datetime::now();
  datetime::Timestamp t1 = t0 + datetime::Milliseconds(500);
  datetime::Timestamp t2 = t1 + datetime::Milliseconds(500);
  datetime::Timestamp t3 = t2 + datetime::Milliseconds(500);
};

TEST_F(MaxChangeRateFilterTests, InitValue) {
  auto default_filter = MaxChangeRateFilter(settings_);
  EXPECT_EQ(default_filter.get_value(), 0.f);

  auto set_filter = MaxChangeRateFilter(settings_, 1.0f);
  EXPECT_EQ(set_filter.get_value(), 1.0f);
}

TEST_F(MaxChangeRateFilterTests, CheckChangeOnFullHalfPeriod) {
//  given:
  auto filter = MaxChangeRateFilter(settings_, 0.f, t0);
//  when:
  filter.add_sample(1.0f, t1);
//  then:
  EXPECT_EQ(filter.get_value(), .5f);
}

TEST_F(MaxChangeRateFilterTests, CheckFilterDoesNotChangeOnTheSameTimestamp) {
//  given:
  auto filter = MaxChangeRateFilter(settings_, 0.f, t0);
//  when:
  filter.add_sample(1.0f, t0);
//  then:
  EXPECT_EQ(filter.get_value(), 0.f);
}

TEST_F(MaxChangeRateFilterTests, CheckFilterResetsOnPreviousTimestamp) {
//  given:
  auto filter = MaxChangeRateFilter(settings_, 0.f, t1);
//  when:
  filter.add_sample(0.33f, t0);
//  then:
  EXPECT_EQ(filter.get_value(), 0.33f);
}

TEST_F(MaxChangeRateFilterTests, CheckChangeOnFullTimePeriod) {
//  given:
  auto filter = MaxChangeRateFilter(settings_, 0.f, t0);
//  when:
  filter.add_sample(1.0f, t2);
//  then:
  EXPECT_EQ(filter.get_value(), 1.0f);
}

TEST_F(MaxChangeRateFilterTests, CheckFilterDoesNotOvershoot) {
//  given:
  auto filter = MaxChangeRateFilter(settings_, 0.f, t0);
//  when:
  filter.add_sample(1.0f, t3);
//  then:
  EXPECT_EQ(filter.get_value(), 1.0f);
}

TEST_F(MaxChangeRateFilterTests, CheckFilterWorksInMidRange) {
//  given:
  auto filter = MaxChangeRateFilter(settings_, 0.5f, t0);
//  when:
  filter.add_sample(0.8f, t1);
//  then:
  EXPECT_EQ(filter.get_value(), 0.65f);
}

TEST_F(MaxChangeRateFilterTests, CheckAddingTheSameSampleTwice) {
//  given:
  auto filter = MaxChangeRateFilter(settings_, 0.5f, t0);
//  when:
  filter.add_sample(0.8f, t1);
  filter.add_sample(0.8f, t1);
//  then:
  EXPECT_EQ(filter.get_value(), 0.65f);
}
}