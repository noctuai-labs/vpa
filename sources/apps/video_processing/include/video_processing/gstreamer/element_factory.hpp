#pragma once

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/bin.hpp"

namespace nct::gstreamer {

/**
 * A simple factory that wraps around Gstreamer API mechanisms
 * to create usable elements.
 */
class ElementFactory {
 public:
  [[nodiscard]] static std::unique_ptr<IElement> create_element(const std::string_view &factory_name,
                                                                const std::string &element_name = "");
  [[nodiscard]] static std::unique_ptr<IBinElement> create_bin(const std::string &element_name = "");
  [[nodiscard]] static bool exists(const std::string_view &factory_name);

  template <typename T>
  [[nodiscard]] static bool exists() {
    return exists(T::factory_name);
  }
};

class ElementNameFactory {
 public:
  static std::string create(const std::string &component_name);
};

class InvalidFactoryName : public PipelineError {
 public:
  explicit InvalidFactoryName(const std::string_view &name) :
      PipelineError("Factory named: " + std::string(name) + " does not exist."),
      name(name) {}

  std::string name;
};

}