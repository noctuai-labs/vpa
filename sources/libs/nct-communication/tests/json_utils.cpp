#include <gtest/gtest.h>

#include "json_utils.hpp"
#include "nct_json/json.hpp"

namespace nct::testing {

void check_json_content_equal(const std::string &lhs, const std::string &rhs) {
  const auto json1 = nlohmann::json::parse(lhs);
  const auto json2 = nlohmann::json::parse(rhs);

  EXPECT_EQ(json1, json2);
}

void check_json_message_payload_equals(const std::string &lhs, const std::string &rhs) {
  constexpr std::string_view MESSAGE_FIELD_NAME = "message";
  constexpr std::string_view PAYLOAD_FIELD_NAME = "payload";
  const auto json1 = nlohmann::json::parse(lhs)[MESSAGE_FIELD_NAME][PAYLOAD_FIELD_NAME];
  const auto json2 = nlohmann::json::parse(rhs)[MESSAGE_FIELD_NAME][PAYLOAD_FIELD_NAME];

  EXPECT_EQ(json1, json2);
}
}
