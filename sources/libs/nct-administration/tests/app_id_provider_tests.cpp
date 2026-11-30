#include <gtest/gtest.h>

#include <nct_administration/app_id.hpp>

namespace nct::adm {

class AppIDProviderTests : public testing::Test {

};

TEST_F(AppIDProviderTests, CheckTwoInstancesDifferentDefault) {
  auto first = AppIDProvider();
  auto second = AppIDProvider();

  EXPECT_NE(first.get(), second.get());
}

TEST_F(AppIDProviderTests, CheckOverride) {
  auto first = AppIDProvider();
  auto second = AppIDProvider();

  second.override(first.get());

  EXPECT_EQ(first.get(), second.get());
}
}
