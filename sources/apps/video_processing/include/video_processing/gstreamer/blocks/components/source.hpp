#pragma once
#include "video_processing/gstreamer/element.hpp"
#include <nct_core/stream.hpp>

namespace nct::gstreamer {

class ISource : public virtual IElement, public virtual IProducerElement, public virtual IPipelineComponent {
 public:
  ~ISource() override = default;

  virtual void reset() = 0;
};

}