#include "video_processing/gstreamer/bus/warning.hpp"
#include <ostream>

namespace nct::gstreamer::bus {

WarningMessage::WarningMessage(GstMessage *message) : Message(message) {
  gst_message_parse_warning(message, &error, &debug_string);

  if (error == nullptr) {
    throw MessageParsingError("Could not parse the warning message");
  }
}

WarningMessage::~WarningMessage() {
  g_error_free(error);
  g_free(debug_string);
}

std::ostream &operator<<(std::ostream &os, const WarningMessage &w) {
  os << static_cast<const Message &>(w) << " of type Warning: [" << w.debug_string << "] code: " << w.error->code
     << " domain: " << g_quark_to_string(w.error->domain);
  return os;
}

}

