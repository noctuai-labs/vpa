#pragma once

#include <string>

namespace nct::ml::tensorrt {
/**
 * Simply creates the directory where the cached TRT Engine should be placed.
 */
class CacheResolver {
 public:
  /**
   * @return the path to store cached engine file.
   */
  [[nodiscard]] static std::string get_cached_engine_path(const std::string &cache_directory,
                                                          const std::string &model_onnx_path);
 private:
  std::string engine_path;

  inline const static char *ENGINE_EXTENSION = ".engine";
};

}