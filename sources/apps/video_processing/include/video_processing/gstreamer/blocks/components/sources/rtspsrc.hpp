#pragma once

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/element_linker.hpp"
#include <nct_core/stream.hpp>

namespace nct::gstreamer {

class RTSPSrc : public SimpleElement {
 public:
  explicit RTSPSrc(const StreamSettings &stream_settings, const std::shared_ptr<IPad> &next_element_src)
      : SimpleElement(factory_name), stream_settings_(stream_settings), next_element_src_(next_element_src) {
    element_ptr->on_pad_added_callback([this](IElement &element, IPad &pad) {
      Log::info(LOG_TAG, "Detected new pad on element: " + SimpleElement::get_name() + " [" + pad.get_name() + "]");

      // TODO: Check if it's video pad!
      ElementLinker::link(pad, *next_element_src_);
    });

    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "latency", stream_settings.latency_ms, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "location", stream_settings.uri.c_str(), nullptr);

    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "user-id", stream_settings.username.c_str(), nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "user-pw", stream_settings.password.c_str(), nullptr);
  };

  static constexpr std::string_view factory_name = "rtspsrc";

 private:
  static constexpr std::string_view LOG_TAG = factory_name;
  StreamSettings stream_settings_;

  std::shared_ptr<IPad> sink_pad_;
  std::shared_ptr<IPad> next_element_src_;
};

}