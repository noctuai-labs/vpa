#pragma once
#include "video_processing/gstreamer/blocks/components/sink.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/nvvideoconvert.hpp"
#include "video_processing/gstreamer/blocks/components/sinks/nvdsosd.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/element_factory.hpp"
#include "video_processing/gstreamer/element_linker.hpp"

namespace nct::gstreamer {

class Xvimagesink : public virtual SimpleElement,
                    public IConsumerElement {
 public:
  explicit Xvimagesink(const std::string &name = "") :
      SimpleElement(factory_name, name) {
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "sync", FALSE, nullptr);
    sink_pad = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SINK);
  }

  [[nodiscard]] std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad;
  }

  static constexpr std::string_view factory_name = "xvimagesink";
 private:
  std::shared_ptr<IPad> sink_pad;
};

class Autovideosink : public SimpleElement,
                      public virtual IConsumerElement {
 public:
  explicit Autovideosink(const std::string &name = "") :
      SimpleElement(factory_name, name) {
    sink_pad = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SINK);
  }

  [[nodiscard]] std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad;
  }

  static constexpr std::string_view factory_name = "autovideosink";
 private:
  std::shared_ptr<IPad> sink_pad;
};

class ScreenSink : public SimpleBinElement,
                   public virtual ISink {
 public:
  ScreenSink() : SimpleBinElement(ElementNameFactory::create("ScreenSink")) {
    SimpleBinElement::add_child_element(queue_);
    SimpleBinElement::add_child_element(nvvideoconvert_);

    ElementLinker::link(queue_, nvvideoconvert_);
#ifdef PLATFOM_TEGRA
    SimpleBinElement::add_child_element(autovideosink_);
    ElementLinker::link(nvvideoconvert_, autovideosink_);
#else
    SimpleBinElement::add_child_element(imagesink_);
    ElementLinker::link(nvvideoconvert_, imagesink_);
#endif
    sink_pad = SimpleBinElement::add_ghost_pad(
        *queue_.get_sink_pad(),
        PAD_NAME_DEFAULT_SINK
    );
  }

  std::shared_ptr<IPad> get_sink_pad() const override {
    return sink_pad;
  }
 private:
  std::shared_ptr<IPad> sink_pad;
  Queue queue_;
  Nvvideoconvert nvvideoconvert_;

#ifdef PLATFOM_TEGRA
  Autovideosink autovideosink_;
#else
  Xvimagesink imagesink_;
#endif

};
}