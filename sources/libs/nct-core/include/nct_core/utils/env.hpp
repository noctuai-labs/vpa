#pragma once
#include <string>

namespace nct {

class EnvProvider {
 public:
  [[nodiscard]] static std::string get(const std::string_view& env_name, const std::string& default_val);
  [[nodiscard]] static int get(const std::string_view& env_name, int default_val);
  [[nodiscard]] static float get(const std::string_view& env_name, float default_val);
};

}