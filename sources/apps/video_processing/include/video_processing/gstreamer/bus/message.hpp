#pragma once

#include <nct_core/exceptions.hpp>
#include "video_processing/gstreamer/element.hpp"
#include <ostream>

namespace nct::gstreamer::bus {

class Message {
 public:
  explicit Message(GstMessage* gst_message);
  virtual ~Message() = default;
  [[nodiscard]] std::shared_ptr<IElement> get_source_element() const;

  friend std::ostream &operator<<(std::ostream &os, const Message &m);
 private:
  std::shared_ptr<IElement> element;
};

class MessageParsingError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

std::ostream &operator<<(std::ostream &os, const Message &m);

}