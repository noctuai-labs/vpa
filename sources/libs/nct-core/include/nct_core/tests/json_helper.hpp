#pragma once

#include <string>
#include <regex>
#include <sstream>
#include <map>

namespace nct::test {

using ReplacementsMap = std::map<std::string, std::string>;

class JsonHelper {
 public:
  explicit JsonHelper(const ReplacementsMap &replacements) :
      replacements_(replacements) {}

  [[nodiscard]] std::string create(const std::string &original_content) const {
    auto content = original_content;

    for (const auto &[key, val] : replacements_) {
      std::stringstream ss;
      ss << "\\{\\{" << key << "\\}\\}";
      auto pattern = ss.str();
      content = std::regex_replace(content, std::regex(pattern), val);
    }

    return content;
  }
 private:
  const ReplacementsMap replacements_;
};
}