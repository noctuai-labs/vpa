#pragma once
#include "message.hpp"

#include <nct_core/exceptions.hpp>
#include <gst/gst.h>
#include <ostream>

namespace nct::gstreamer::bus {

enum class ElementState {
  PENDING,
  READY,
  PAUSED,
  PLAYING,
  EMPTY,
};

std::ostream &operator<<(std::ostream &os, ElementState& m);

class StatusChangedMessage : public Message {
 public:
  explicit StatusChangedMessage(GstMessage *message);

  ElementState old_state;
  ElementState new_state;

  friend std::ostream &operator<<(std::ostream &os, const StatusChangedMessage &m);
};

}