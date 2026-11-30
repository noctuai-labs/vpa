#include "nct_core/utils/env.hpp"
#include "nct_core/log.hpp"
#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct {

constexpr std::string_view LOG_TAG = "EnvProvider";

std::string EnvProvider::get(const std::string_view &env_name, const std::string &default_val) {
  auto env_val = std::getenv(env_name.data());

  if (env_val == nullptr) {
    Log::debug(LOG_TAG,
               fmt::format("Environment variable: {} does not exist. Returning default: {}", env_name, default_val));
    return default_val;
  }

  return std::string(env_val);
}

int EnvProvider::get(const std::string_view &env_name, int default_val) {
  auto env_val = std::getenv(env_name.data());

  if (env_val == nullptr) {
    Log::debug(LOG_TAG,
               fmt::format("Environment variable: {} does not exist. Returning default: {}", env_name, default_val));
    return default_val;
  }

  try {
    return std::stoi(env_val);
  } catch (const std::invalid_argument &_) {
    Log::error(LOG_TAG,
               fmt::format("Environment variable: {}=\"{}\" Cannot be parsed to integer type. Returning default: {}",
                           env_name, env_val, default_val));
    return default_val;
  }
}

float EnvProvider::get(const std::string_view &env_name, float default_val) {
  auto env_val = std::getenv(env_name.data());

  if (env_val == nullptr) {
    Log::debug(LOG_TAG,
               fmt::format("Environment variable: {} does not exist. Returning default: {}", env_name, default_val));
    return default_val;
  }

  try {
    return std::stof(env_val);
  } catch (const std::invalid_argument &_) {
    Log::error(LOG_TAG,
               fmt::format("Environment variable: {}=\"{}\" Cannot be parsed to float type. Returning default: {}",
                           env_name, env_val, default_val));
    return default_val;
  }
}
}