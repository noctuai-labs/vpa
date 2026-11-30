#include "video_processing/gstreamer/bus/status_changed.hpp"
#include <map>

namespace nct::gstreamer::bus {

static const auto &get_element_state_mapping() {
  static auto state_mapping = std::map<GstState, ElementState>(
      {
          {GST_STATE_READY, ElementState::READY},
          {GST_STATE_PLAYING, ElementState::PLAYING},
          {GST_STATE_PAUSED, ElementState::PAUSED},
          {GST_STATE_VOID_PENDING, ElementState::PENDING},
          {GST_STATE_NULL, ElementState::EMPTY}
      }
  );

  return state_mapping;
}

static auto get_element_state(const GstState &gst_state) {
  auto &state_mapping = get_element_state_mapping();

  auto state_entity_it = state_mapping.find(gst_state);

  if (state_entity_it == state_mapping.end()) {
    throw MessageParsingError("Could not parse GstState");
  }
  return state_entity_it->second;
}

StatusChangedMessage::StatusChangedMessage(GstMessage *message) :
    Message(message) {
  GstState gst_old_state;
  GstState gst_new_state;
  gst_message_parse_state_changed(message, &gst_old_state, &gst_new_state, nullptr);

  new_state = get_element_state(gst_new_state);
  old_state = get_element_state(gst_old_state);
}


std::ostream &operator<<(std::ostream &os, const ElementState &state) {
  switch (state) {
    case ElementState::PENDING: os << "PENDING";
      break;
    case ElementState::READY: os << "READY";
      break;
    case ElementState::PAUSED: os << "PAUSED";
      break;
    case ElementState::PLAYING: os << "PLAYING";
      break;
    case ElementState::EMPTY: os << "EMPTY";
      break;
  }
  return os;
}

std::ostream &operator<<(std::ostream &os, const StatusChangedMessage &m) {
  os << static_cast<const Message &>(m) << " of type STATUS_CHANGED (from: " << m.old_state << " to " << m.new_state
     << ")";
  return os;
}

}
