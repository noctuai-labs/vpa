#include "cache_resolver.hpp"
#include "boost/filesystem.hpp"

namespace nct::ml::tensorrt {

using namespace boost::filesystem;

inline path operator+(path left, const path& right) { return path(std::move(left)) += right; }

std::string CacheResolver::get_cached_engine_path(const std::string &cache_directory,
                                                  const std::string &model_onnx_path) {
  auto onnx_model_path_converted = path(model_onnx_path);
  auto cache_dir_path_converted = path(cache_directory);

  auto onnx_model_stem = onnx_model_path_converted.stem();
  auto onnx_model_parent_directory = onnx_model_path_converted.parent_path();

  auto engine_filename = onnx_model_stem.string() + ENGINE_EXTENSION;
  return (cache_dir_path_converted / onnx_model_parent_directory / path(engine_filename)).string();
}
}