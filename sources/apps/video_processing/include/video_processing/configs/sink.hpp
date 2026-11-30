#pragma once
#include <vector>
#include <string>
#include <optional>
#include "nct_core/geometry/primitives.hpp"

namespace nct {
/**
 * Configuration suitable for the sink elements
 */
struct SinkConfig {
  /**
   * URI of te sink (can point to both local file and the remote storage, will be treated
   * respectevly depending on the context
   */
  std::string uri;
};

enum class SinkType {
  SCREEN,
  FILE_MP4
};

enum class SinkMode {
  TILED,
  SEPARATED
};

/**
 * Type alias for the entire group of sources to create
 */
using SinksConifg = std::vector<std::pair<SinkType, SinkConfig>>;

struct StreamTilerConfig {
  int rows;
  int cols;
  Resolution resolution;
};

struct SinkBlockConfig {
  SinkMode mode;
  SinksConifg config;
  std::optional<StreamTilerConfig> tiler_config;
};

}