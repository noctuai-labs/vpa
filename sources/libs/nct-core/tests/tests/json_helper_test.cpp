#include <gtest/gtest.h>
#include <nct_core/tests/json_helper.hpp>

namespace nct::test {

class JsonHelperTest : public ::testing::Test {

};

TEST_F(JsonHelperTest, CheckSingleReplacement) {
  auto json_helper = JsonHelper(ReplacementsMap({
                                                    {"TIMESTAMP", "replaced_timestamp"}
                                                }));

  auto val = "{\n"
             "    \"v1\": true,\n"
             "    \"v2\": 123,\n"
             "    \"v3\": \"{{TIMESTAMP}}\"\n"
             "}";

  auto expected = "{\n"
                  "    \"v1\": true,\n"
                  "    \"v2\": 123,\n"
                  "    \"v3\": \"replaced_timestamp\"\n"
                  "}";

  EXPECT_EQ(json_helper.create(val), expected);
}

TEST_F(JsonHelperTest, CheckMultipleReplacement) {
  auto json_helper = JsonHelper(ReplacementsMap({
                                                    {"TIMESTAMP", "replaced_timestamp"},
                                                    {"second_v", "SECOND_VALUE"}
                                                }));

  auto val = "{\n"
             "    \"v1\": true,\n"
             "    \"v2\": 123,\n"
             "    \"v3\": \"{{TIMESTAMP}}\",\n"
             "    \"timestamp\": \"{{second_v}}\"\n"
             "}";

  auto expected = "{\n"
                  "    \"v1\": true,\n"
                  "    \"v2\": 123,\n"
                  "    \"v3\": \"replaced_timestamp\",\n"
                  "    \"timestamp\": \"SECOND_VALUE\"\n"
                  "}";

  EXPECT_EQ(json_helper.create(val), expected);
}

}
