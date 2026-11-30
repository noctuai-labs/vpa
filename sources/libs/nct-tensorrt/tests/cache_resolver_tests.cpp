#include <gtest/gtest.h>
#include "cache_resolver.hpp"

namespace nct::ml::tensorrt {

TEST(CacheResolver, CheckSimpleEnginePath) {
  // Given:
  auto cache_dir = "";
  auto model_path = "/opt/noctuai/models/onnx/awesome_model.onnx";

  // When:
  auto result_path = CacheResolver::get_cached_engine_path(cache_dir, model_path);

  // Then:
  EXPECT_EQ("/opt/noctuai/models/onnx/awesome_model.engine", result_path);
}

TEST(CacheResolver, CheckWithHiddenDir) {
  // Given:
  auto cache_dir = "/home/user/.noctuai/trt_engines";
  auto model_path = "/opt/noctuai/models/onnx/awesome_model.onnx";

  // When:
  auto result_path = CacheResolver::get_cached_engine_path(cache_dir, model_path);

  // Then:
  EXPECT_EQ("/home/user/.noctuai/trt_engines/opt/noctuai/models/onnx/awesome_model.engine", result_path);
}

}
