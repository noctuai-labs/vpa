#pragma once

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/configs/sink.hpp"
#include <nct_settings/sinks.hpp>

namespace nct::gstreamer {

struct StreamTilerSettings {
  Resolution resolution = Resolution(1920, 1080);
  int rows = 1;
  int cols = 1;
  std::optional<int> focus;

  bool operator==(const StreamTilerSettings &rhs) const {
    return resolution == rhs.resolution &&
        rows == rhs.rows &&
        cols == rhs.cols &&
        focus == rhs.focus;
  }
  bool operator!=(const StreamTilerSettings &rhs) const {
    return !(rhs == *this);
  }
};

class NvMultiStreamTiler : public SimpleSISOElement {
 public:
  explicit NvMultiStreamTiler(const StreamTilerSettings &settings = {}) :
      SimpleSISOElement(factory_name),
      settings_(settings) {
    configure();
  }

  void reconfigure(const StreamTilerSettings &settings) {
    settings_ = settings;
    configure();
  }

  static constexpr std::string_view factory_name = "nvmultistreamtiler";
 private:
  static constexpr std::string_view PROPERTY_NAME_ROWS = "rows";
  static constexpr std::string_view PROPERTY_NAME_COLS = "columns";
  static constexpr std::string_view PROPERTY_NAME_WIDTH = "width";
  static constexpr std::string_view PROPERTY_NAME_HEIGHT = "height";
  static constexpr std::string_view PROPERTY_NAME_FOCUS = "show-source";

  StreamTilerSettings settings_;

  void configure() {
    auto &resolution = settings_.resolution;

    set_property(PROPERTY_NAME_ROWS, settings_.rows);
    set_property(PROPERTY_NAME_COLS, settings_.cols);
    set_property(PROPERTY_NAME_WIDTH, resolution.width);
    set_property(PROPERTY_NAME_HEIGHT, resolution.height);

    if (settings_.focus)
      set_property(PROPERTY_NAME_FOCUS, *settings_.focus);
  }
};
}