#pragma once
#include "nct_json/json.hpp"
#include <gtest/gtest.h>

namespace nct::testing {

void check_json_content_equal(const std::string& lhs, const std::string& rhs);
void check_json_message_payload_equals(const std::string &lhs, const std::string &rhs);
}