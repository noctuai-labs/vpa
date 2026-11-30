#pragma once

#include "video_processing/gstreamer/element.hpp"
#include <nct_core/geometry/primitives.hpp>
#include <nct_core/exceptions.hpp>

namespace nct::gstreamer {

struct StreamMuxerConfig {
  uint32_t batch_size = 40;
};

}