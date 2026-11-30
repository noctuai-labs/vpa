#pragma once

#include "video_processing/gstreamer/simple_element.hpp"

namespace nct::gstreamer {

/**
 * An implementation of the nvdsosd plugin.
 * This is the plugin responsible for drawing the deepstream's metadata.
 */
class Nvdsosd : public SimpleSISOElement {
 public:
  explicit Nvdsosd(const std::string &name = ""): 
    SimpleSISOElement(factory_name, name) {}

  static constexpr std::string_view factory_name = "nvdsosd";
};

}