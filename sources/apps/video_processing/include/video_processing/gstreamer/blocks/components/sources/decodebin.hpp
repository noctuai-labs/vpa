#pragma once

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/element_linker.hpp"

namespace nct::gstreamer {

class Decodebin : public SimpleElement,
                  public virtual IConsumerElement {
 public:
  explicit Decodebin(const std::shared_ptr<IPad>& next_element_src)
      : SimpleElement(factory_name),
      next_element_src_(next_element_src) {
    element_ptr->on_pad_added_callback([this](IElement &element, IPad &pad) {
      Log::info(LOG_TAG, "Detected new pad on element: " + SimpleElement::get_name() + " [" + pad.get_name() + "]");

      // TODO: Check if it's video pad
      ElementLinker::link(pad, *next_element_src_);
    });

    sink_pad_ = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SINK);
  };

  std::shared_ptr<IPad> get_sink_pad() const override { return sink_pad_; }
  static constexpr std::string_view factory_name = "decodebin";
 private:
  static constexpr std::string_view LOG_TAG = factory_name;

  std::shared_ptr<IPad> sink_pad_;
  std::shared_ptr<IPad> next_element_src_;
};

}