#pragma once
#include "video_processing/gstreamer/simple_element.hpp"

#include <string>

namespace nct::gstreamer {

struct IdentitySettings {
  uint32_t sleep_time_ms = 0;
  bool sync = false;
};

class Identity : public SimpleSISOElement {
 public:
  explicit Identity(const IdentitySettings& settings = {}) :
      SimpleSISOElement(factory_name) {

    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "sync", settings.sync, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "sleep-time", settings.sleep_time_ms * 1000u, nullptr);
//    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "sync", false, nullptr);
  }
  static constexpr std::string_view factory_name = "identity";
};

}