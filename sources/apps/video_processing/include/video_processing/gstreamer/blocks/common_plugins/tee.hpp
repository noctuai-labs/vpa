#pragma once
#include <memory>
#include <string>
#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/pad.hpp"
#include "video_processing/gstreamer/simple_element.hpp"

namespace nct::gstreamer {

class Tee : public virtual SimpleElement,
            public IConsumerElement {
 public:
  explicit Tee() : SimpleElement(factory_name) {
    sink_pad_ = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SINK);
  }

  std::shared_ptr<IPad> get_sink_pad() const override { return sink_pad_; }

  [[nodiscard]] std::shared_ptr<IPad> get_next_free_pad() {
    auto next_pad_name = std::string(PAD_PREFIX_SOURCE) + std::to_string(next_src_num_++);

    return element_ptr->get_request_pad(next_pad_name);
  }

  static constexpr std::string_view factory_name = "tee";
 private:
  static constexpr std::string_view PAD_PREFIX_SOURCE = "src_";
  int next_src_num_ = 0;

  std::shared_ptr<IPad> sink_pad_;
};

}