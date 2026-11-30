#pragma once
#include "video_processing/gstreamer/simple_element.hpp"

#include <string>

namespace nct::gstreamer {

class Nvvideoconvert : public SimpleSISOElement {
 public:
  explicit Nvvideoconvert() :
      SimpleSISOElement(factory_name) {
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "output-buffers", 30, nullptr);
  }
  static constexpr std::string_view factory_name = "nvvideoconvert";
};

class Videoconvert : public SimpleSISOElement {
 public:
  explicit Videoconvert() :
      SimpleSISOElement(factory_name) {
  }
  static constexpr std::string_view factory_name = "videoconvert";
};

}