#pragma once
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/element_linker.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/queue.hpp"

namespace nct::gstreamer {

class Nvstreamdemux : public SimpleElement, public IConsumerElement {
 public:
  Nvstreamdemux() : SimpleElement(factory_name) {
    sink_pad_ = SimpleElement::get_static_pad("sink");
  }

  std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad_;
  }

  static constexpr std::string_view factory_name = "nvstreamdemux";
 private:
  std::shared_ptr<IPad> sink_pad_;
};

class StreamSelector : public SimpleElement,
                       public virtual IProducerElement,
                       public virtual IConsumerElement {
 public:
  explicit StreamSelector(guint32 src_id) : SimpleElement("nvstreamdemux"), src_id_(src_id) {

    sink_pad_ = SimpleElement::get_static_pad(PAD_NAME_DEFAULT_SINK);
    src_pad_ = SimpleElement::get_request_pad("src_" + std::to_string(src_id_));
  }

  std::shared_ptr<IPad> get_source_pad() const override { return src_pad_; }
  std::shared_ptr<IPad> get_sink_pad() const override { return sink_pad_; }

  static constexpr std::string_view factory_name = "nvstreamdemux";
 private:
  guint32 src_id_;

  std::shared_ptr<IPad> src_pad_;
  std::shared_ptr<IPad> sink_pad_;
};
}