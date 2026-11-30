#pragma once
#include "video_processing/gstreamer/element_linker.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/element_factory.hpp"

#include "video_processing/gstreamer/blocks/common_plugins/identity.hpp"
#include "video_processing/gstreamer/bus/event.hpp"

namespace nct::gstreamer {

struct H264EncodingSettings {
  int bitrate_kbps = 2048; // kbps
};

class X264Enc : public SimpleSISOElement {
 public:
  explicit X264Enc(const H264EncodingSettings &settings = {}) : SimpleSISOElement(factory_name), settings_(settings) {
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "speed-preset", 6, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "b-adapt", FALSE, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "bframes", 0, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "key-int-max", 5, nullptr);
  }

  static constexpr std::string_view factory_name = "x264enc";
 private:
  H264EncodingSettings settings_;
};

class H264Parse : public SimpleSISOElement {
 public:
  explicit H264Parse() : SimpleSISOElement(factory_name) {
  }

  static constexpr std::string_view factory_name = "h264parse";
 private:
};


class Nvv4l2h264enc : public SimpleSISOElement{
 public:
  explicit Nvv4l2h264enc(const H264EncodingSettings &settings = {}) : SimpleSISOElement(factory_name), settings_(settings) {
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "profile", 2, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "tuning-info-id", 3, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "control-rate", 1, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "iframeinterval", 5, nullptr);
    configure();
  }

//  void reconfigure(const H264EncodingSettings &settings) override {
//    settings_ = settings;
//    configure();
//  }

  static constexpr std::string_view factory_name = "nvv4l2h264enc";
 private:
  H264EncodingSettings settings_;

  void configure() {
//    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()),
//                 "bitrate",
//                 static_cast<unsigned int>(settings_.bitrate_kbps),
//                 nullptr);
  }
};
struct RTSPOutputSettings {
  std::string location;
  int latency_ms = 500;
};

class Rtspclientsink : public virtual SimpleElement, public virtual IConsumerElement {
 public:
  explicit Rtspclientsink(const RTSPOutputSettings &settings) : SimpleElement(factory_name), settings_(settings) {
    configure();
  }

  static constexpr std::string_view factory_name = "rtspclientsink";

  std::shared_ptr<IPad> get_sink_pad() const override {
    return element_ptr->get_request_pad("sink_0");
  }
 private:
  RTSPOutputSettings settings_;

  void configure() {
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()),
                 "location",
                 settings_.location.c_str(),
                 nullptr);
  }
};

struct RTSPSinkSettings {
  RTSPOutputSettings rtsp;
  H264EncodingSettings encoding;
};

//class RTSPInvalidServerListener : public bus::EventListener {
// public:
//  void on_resource_error(const bus::ResourceError &error) override {
//    Log::error("Probably things were wrong with rtsp server- resource not found?");
//    abort();
//  }
//};

class RTSPSink : public SimpleBinElement, public virtual ISink {
 public:
  explicit RTSPSink(const RTSPSinkSettings &settings) :
      SimpleBinElement(ElementNameFactory::create("RTSP_Sink_Bin")),
      rtspclientsink_(settings.rtsp) {

    SimpleBinElement::add_child_element(queue_);
    SimpleBinElement::add_child_element(nvvideoconvert_);
    SimpleBinElement::add_child_element(encoder_);
    SimpleBinElement::add_child_element(rtspclientsink_);

    ElementLinker::link(queue_, nvvideoconvert_);
    ElementLinker::link(nvvideoconvert_, encoder_);
    ElementLinker::link(encoder_, rtspclientsink_);

    sink_pad_ = add_ghost_pad(*queue_.get_sink_pad(), PAD_NAME_DEFAULT_SINK);
  }

  std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad_;
  }

//  void on_added_to_pipeline(Pipeline &pipeline) override {
//    pipeline.add_bus_listener(rtspclientsink_.get_name(), std::make_shared<RTSPInvalidServerListener>());
//    SimpleBinElement::on_added_to_pipeline(pipeline);
//  }
 private:
  std::shared_ptr<IPad> sink_pad_;

  Queue queue_;
  Nvvideoconvert nvvideoconvert_;
  X264Enc encoder_;
  Rtspclientsink rtspclientsink_;
};


}
