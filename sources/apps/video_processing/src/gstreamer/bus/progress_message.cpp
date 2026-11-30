#include "video_processing/gstreamer/bus/progress_message.hpp"
#include <ostream>

namespace nct::gstreamer::bus {

ProgressMessage::ProgressMessage(GstMessage *message) : Message(message) {
  gchar* ccode;
  gchar* ctext;
  gst_message_parse_progress(message, &progress_type, &ccode, &ctext);

  code = std::string(ccode);
  text = std::string(ctext);

  g_free(ccode);
  g_free(ctext);
}

std::ostream &operator<<(std::ostream &os, const ProgressMessage &message) {
  os << static_cast<const Message &>(message)
    << " code: " << message.code
    << " text: " << message.text
    << " progress_type: " << message.progress_type;
  return os;
}

}

