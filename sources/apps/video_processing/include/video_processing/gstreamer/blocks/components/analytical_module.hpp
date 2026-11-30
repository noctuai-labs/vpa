#pragma once
#include "video_processing/gstreamer/element.hpp"

namespace nct::gstreamer {

class AAnalyticModule : public SimpleSISOElement {
 public:
  explicit AAnalyticModule(std::string_view factory_name) : SimpleSISOElement(factory_name) {}

  void set_use_tracker(bool use_tracker) {
    g_object_set(G_OBJECT(get_gst_element_ptr()), PROPERTY_NAME_USE_TRACKER.data(), use_tracker, nullptr);
  }

 protected:
  static constexpr std::string_view PROPERTY_NAME_ANALYTICS_SETTINGS = "analytic-settings";
  static constexpr std::string_view PROPERTY_NAME_USE_TRACKER = "use-tracker";
};

}