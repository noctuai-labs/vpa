#pragma once

#include <string>
#include "nct_core/exceptions.hpp"
#include "nct_core/log.hpp"
#include <sstream>

namespace nct::test {

class AssetPathResolver {
 public:
  explicit AssetPathResolver(const std::string &asset_dirname = "") :
      asset_dirname(asset_dirname) {}

  [[nodiscard]] std::string resolve(const std::string &relative_path) const {
#ifdef ASSETS_ABSOLUTE_DIR
    auto ss = std::stringstream();
    ss << std::string(ASSETS_ABSOLUTE_DIR) << '/';
    if (!asset_dirname.empty()) {
      ss << asset_dirname << '/';
    }
    ss << relative_path;
    auto path = ss.str();
    Log::debug("AssetPathResolver", "Resolved path: " + path);
    return path;
#else
    throw NoctuaiError("Cannot resolve path - root asset directory is not defined");
#endif
  }
 private:
  const std::string asset_dirname;
};
}