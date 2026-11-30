#pragma once
#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/nvvideoconvert.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/queue.hpp"
#include "video_processing/gstreamer/blocks/components/sink.hpp"
#include "video_processing/gstreamer/element_linker.hpp"

namespace nct::gstreamer::components {

class Nvv4l2h264enc : public SimpleSISOElement {
 public:
  Nvv4l2h264enc() : SimpleSISOElement("x264enc") {}
};

class Mp4Mux : public SimpleElement, public virtual IProducerElement,
               public virtual IConsumerElement {
 public:
  explicit Mp4Mux() : SimpleElement("mp4mux") {
    element_ptr->set_property("streamable", true);
    sink_pad_ = element_ptr->get_request_pad("video_0");
    source_pad_ = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SOURCE);
  }

  std::shared_ptr<IPad> get_source_pad() const override {
    return source_pad_;
  }
  std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad_;
  }

 private:
  std::shared_ptr<IPad> sink_pad_;
  std::shared_ptr<IPad> source_pad_;
};

class Filesink : public SimpleElement, public virtual IConsumerElement {
 public:
  explicit Filesink() : SimpleElement(FACTORY_NAME) {
    element_ptr->set_property("location", std::string("output.mp4"));

  }
  std::shared_ptr<IPad> get_sink_pad() const override {
    return element_ptr->get_static_pad(PAD_NAME_DEFAULT_SINK);
  }

 private:
  static constexpr std::string_view FACTORY_NAME = "filesink";
};

class FileSinkBin : public SimpleBinElement,
                    public virtual ISink {
 public:
  explicit FileSinkBin(const std::string &name = "") :
      SimpleBinElement(name) {

    nvvideoconvert_ = std::make_unique<Nvvideoconvert>();
    nvv4l2h264enc_ = std::make_unique<Nvv4l2h264enc>();
    mp4mux_ = std::make_unique<Mp4Mux>();
    filesink_ = std::make_unique<Filesink>();

    SimpleBinElement::add_child_element(*nvvideoconvert_);
    SimpleBinElement::add_child_element(*nvv4l2h264enc_);
    SimpleBinElement::add_child_element(*mp4mux_);
    SimpleBinElement::add_child_element(*filesink_);

    ElementLinker::link(*nvvideoconvert_, *nvv4l2h264enc_);
    ElementLinker::link(*nvv4l2h264enc_, *mp4mux_);
    ElementLinker::link(*mp4mux_, *filesink_);

    sink_pad_ = SimpleBinElement::add_ghost_pad(*nvvideoconvert_->get_sink_pad(), PAD_NAME_DEFAULT_SINK);
  }

  [[nodiscard]] std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad_;
  }

 private:
  std::unique_ptr<Nvvideoconvert> nvvideoconvert_;
  std::unique_ptr<Nvv4l2h264enc> nvv4l2h264enc_;
  std::unique_ptr<Mp4Mux> mp4mux_;
  std::unique_ptr<Filesink> filesink_;

  std::shared_ptr<IPad> sink_pad_;
};
}
