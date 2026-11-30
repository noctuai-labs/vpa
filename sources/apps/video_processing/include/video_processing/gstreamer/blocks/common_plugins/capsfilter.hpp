#pragma once
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/element_factory.hpp"
#include "video_processing/gstreamer/element_linker.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/queue.hpp"
#include <string>

namespace nct::gstreamer {

struct Framerate {
  int nominator;
  int denominator = 1;
};

struct VideoCaps {
  Framerate framerate = Framerate{5, 1};
  Resolution resolution = Resolution(1920, 1800);
};

class Videorate : public SimpleSISOElement {
 public:
  explicit Videorate() : SimpleSISOElement(factory_name) {
    g_object_set(element_ptr->get_gst_element_ptr(), "average-period", 1000000000, nullptr);
  }

  static constexpr std::string_view factory_name = "videorate";
};

class VideoCapsFilter : public SimpleSISOElement {
 public:
  explicit VideoCapsFilter(const VideoCaps &video_caps)
      : SimpleSISOElement(factory_name) {
    std::stringstream ss;
    const auto &res = video_caps.resolution;
    const auto &fps = video_caps.framerate;
    ss << "video/x-raw(memory:NVMM), "
       << "width=" << res.width << ", "
       << "height=" << res.height << ", "
       << "framerate=" << fps.nominator << "/" << fps.denominator;
    const auto caps_string = ss.str();

    auto caps = gst_caps_from_string(caps_string.c_str());
    g_object_set(element_ptr->get_gst_element_ptr(), "caps", caps, nullptr);
    gst_caps_unref(caps);
  };

  static constexpr std::string_view factory_name = "capsfilter";
};

class VideoPrepBlock : public SimpleBinElement,
                       public IProducerElement,
                       public IConsumerElement {
 public:
  explicit VideoPrepBlock(const VideoCaps &caps) :
      SimpleBinElement(ElementNameFactory::create("VideoPrepBlock")),
      capsfilter_(caps) {

    SimpleBinElement::add_child_element(nvvideoconvert_);

    sink_pad_ = SimpleBinElement::add_ghost_pad(*nvvideoconvert_.get_sink_pad(), PAD_NAME_DEFAULT_SINK);
    source_pad_ = SimpleBinElement::add_ghost_pad(*nvvideoconvert_.get_source_pad(), PAD_NAME_DEFAULT_SOURCE);
  }

  std::shared_ptr<IPad> get_source_pad() const override { return source_pad_; }
  std::shared_ptr<IPad> get_sink_pad() const override { return sink_pad_; }

 private:
  Videorate videorate_;
  VideoCapsFilter capsfilter_;
  Nvvideoconvert nvvideoconvert_;

  std::shared_ptr<IPad> sink_pad_;
  std::shared_ptr<IPad> source_pad_;
};
}