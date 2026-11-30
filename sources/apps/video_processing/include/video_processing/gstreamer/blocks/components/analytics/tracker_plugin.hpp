#pragma once

#include "../analytical_module.hpp"
#include "video_processing/gstreamer/simple_element.hpp"

namespace nct::gstreamer {

class TrackerPlugin : public AAnalyticModule {
 public:
  TrackerPlugin() : AAnalyticModule(factory_name) {
    static std::string tracker_lib_file_iou = "/opt/nvidia/deepstream/deepstream/lib/libnvds_nvmultiobjecttracker.so";
    static std::string tracker_config = "/opt/noctuai/config/plugins/tracker.yml";

    element_ptr->set_property("ll-lib-file", tracker_lib_file_iou);
    element_ptr->set_property("ll-config-file", tracker_config);
    element_ptr->set_property("enable-past-frame", true);
  }

  static constexpr std::string_view factory_name = "nvtracker";
};

}