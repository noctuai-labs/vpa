#pragma once
#include <string>

namespace nct {

using UUID = std::string;

[[nodiscard]] UUID generate_uuid();

}