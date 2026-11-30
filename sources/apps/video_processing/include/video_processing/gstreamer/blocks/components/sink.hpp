#pragma once
#include "video_processing/configs/sink.hpp"
#include "video_processing/gstreamer/element.hpp"

namespace nct::gstreamer {

/**
 * A base class for the one sink element.
 * This include elements that act as a sink for a single video data stream
 * to a single destination (file, rtsp server, etc.).
 */
class ISink : public virtual IElement,
              public virtual IConsumerElement {
};

}