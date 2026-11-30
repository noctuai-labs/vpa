#include <nct_core/utils/map.hpp>
#include <gtest/gtest.h>

namespace nct {

TEST(MapUtilsTest, GetMapValue) {
//given:
  auto simple_map = std::map<int, std::string>{{1, "some_text"}, {2, "some_more_text"}};
//when:
  auto& result_value = get_or_insert_default(simple_map, 1, "new text");

//then:
  EXPECT_EQ(simple_map.size(), 2);
  EXPECT_EQ(result_value, "some_text");
}

TEST(MapUtilsTest, GetMapDefaultValue) {
//given:
  auto simple_map = std::map<int, std::string>{};
//when:
  auto& result_value = get_or_insert_default(simple_map, 1, "new text");

//then:
  EXPECT_EQ(simple_map.size(), 1);
  EXPECT_EQ(result_value, "new text");
}

TEST(MapUtilsTest, GetDefaultNonTriviallyConstructable) {
//given:
class TestType {
 public:
  explicit TestType(int val1, int val2):
    val1(val1), val2(val2) {}

  const int val1;
  const int val2;
};
  auto simple_map = std::map<int, TestType>{};
//when:
  auto& result_value = get_or_insert_default(simple_map, 1, TestType(33, 35));

//then:
  EXPECT_EQ(simple_map.size(), 1);
  EXPECT_EQ(result_value.val1, 33);
  EXPECT_EQ(result_value.val2, 35);
}
}