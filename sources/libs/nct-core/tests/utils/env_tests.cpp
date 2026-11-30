#include <gtest/gtest.h>
#include <nct_core/utils/env.hpp>

namespace nct {

 class EnvTests : public ::testing::Test {

 };

TEST_F(EnvTests, CheckString) {
  EXPECT_EQ("default_val", EnvProvider::get("NOT_EXISING_ENV", "default_val"));

  ASSERT_EQ(0, setenv("TEST_ENV_SOME_STRING","test string value", 0));
  EXPECT_EQ("test string value", EnvProvider::get("TEST_ENV_SOME_STRING", "default_val"));

  ASSERT_EQ(0, setenv("TEST_ENV_EMPTY_STRING","", 0));
  EXPECT_EQ("", EnvProvider::get("TEST_ENV_EMPTY_STRING", "default_val"));
}


TEST_F(EnvTests, CheckInt) {
  EXPECT_EQ(12, EnvProvider::get("NOT_EXISING_ENV", 12));

  ASSERT_EQ(0, setenv("TEST_ENV_SOME_INT","1827", 0));
  EXPECT_EQ(1827, EnvProvider::get("TEST_ENV_SOME_INT", 1234));

  ASSERT_EQ(0, setenv("TEST_ENV_SOME_NEGATIVE_INT","-1234", 0));
  EXPECT_EQ(-1234, EnvProvider::get("TEST_ENV_SOME_NEGATIVE_INT", 1234));

  ASSERT_EQ(0, setenv("TEST_ENV_NOT_AN_INT","some string, definetly not int", 0));
  EXPECT_EQ(1234, EnvProvider::get("TEST_ENV_NOT_AN_INT", 1234));

  ASSERT_EQ(0, setenv("TEST_ENV_FLOATING_POINT","3712.312", 0));
  EXPECT_EQ(3712, EnvProvider::get("TEST_ENV_FLOATING_POINT", 1234));
}

}
