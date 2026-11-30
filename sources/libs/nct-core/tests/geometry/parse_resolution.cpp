#include <gtest/gtest.h>
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/exceptions.hpp>

namespace nct {

class ResolutionParseTest : public ::testing::Test {

};

TEST_F(ResolutionParseTest, CheckParseValid) {
  EXPECT_EQ(Resolution("1920x1080"), Resolution(1920, 1080));
  EXPECT_EQ(Resolution("1920X1080"), Resolution(1920, 1080));
  EXPECT_EQ(Resolution("1280 x 720"), Resolution(1280, 720));
  EXPECT_EQ(Resolution("1280 X 720"), Resolution(1280, 720));
}

TEST_F(ResolutionParseTest, CheckParseInvalidFormat) {
  EXPECT_THROW(Resolution("19201080"), InvalidArgument);
  EXPECT_THROW(Resolution("1920x1080x"), InvalidArgument);
  EXPECT_THROW(Resolution("1920x1080x21312"), InvalidArgument);
  EXPECT_THROW(Resolution("1920xaddd"), InvalidArgument);
  EXPECT_THROW(Resolution("teaddxaddd"), InvalidArgument);
}

TEST_F(ResolutionParseTest, CheckParseOutOfRange) {
  EXPECT_THROW(Resolution("99999999999999999999999x99999999999999999999999"), InvalidArgument);
}
}