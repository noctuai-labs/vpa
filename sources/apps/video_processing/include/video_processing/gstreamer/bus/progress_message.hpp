#pragma once
#include <gst/gst.h>
#include <nct_core/exceptions.hpp>
#include "message.hpp"
#include <ostream>

namespace nct::gstreamer::bus {

class ProgressMessage : public Message {
 public:
  explicit ProgressMessage(GstMessage *message);
  ~ProgressMessage() override = default;

  std::string code;
  std::string text;
  GstProgressType progress_type;

  friend std::ostream &operator<<(std::ostream &os, const ProgressMessage &message);
};

}