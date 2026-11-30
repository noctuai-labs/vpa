#pragma once

#include "video_processing/gstreamer/blocks/components/sink.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/element_linker.hpp"
#include "video_processing/gstreamer/element_factory.hpp"

namespace nct::gstreamer {

class Fakesink : public SimpleElement,
                 public virtual ISink {
 public:
  explicit Fakesink() : SimpleElement(factory_name) {
    sink_pad_ = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SINK);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "sync", false, nullptr);
  }

  [[nodiscard]] std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad_;
  }

  static constexpr std::string_view factory_name = "fakesink";
 private:
  std::shared_ptr<IPad> sink_pad_;
};

class FakesinkBin : public SimpleBinElement,
                    public virtual ISink {
 public:
  explicit FakesinkBin() :
  SimpleBinElement(ElementNameFactory::create("FakesinkBin")) {
    SimpleBinElement::add_child_element(queue_);
    SimpleBinElement::add_child_element(fakesink_);

    ElementLinker::link(queue_, fakesink_);

    sink_pad_ = SimpleBinElement::add_ghost_pad(*queue_.get_sink_pad(), PAD_NAME_DEFAULT_SINK);
  }

  [[nodiscard]] std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad_;
  }

  static constexpr std::string_view factory_name = "fakesink";
 private:
  std::shared_ptr<IPad> sink_pad_;
  Queue queue_;
  Fakesink fakesink_;
};

}