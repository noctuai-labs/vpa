#include "video_processing/gstreamer/bus/errors/domain.hpp"
#include <gst/gst.h>
#include <map>
#include <ostream>

namespace nct::gstreamer::bus {

static const std::map<uint32_t, Domain> &get_domain_map() {
  static auto domain_map = std::map<uint32_t, Domain>{
      {GST_RESOURCE_ERROR, Domain::RESOURCE},
      {GST_CORE_ERROR, Domain::CORE},
      {GST_LIBRARY_ERROR, Domain::LIBRARY},
      {GST_STREAM_ERROR, Domain::STREAM},
  };

  return domain_map;
}

static Domain parse_domain(uint32_t domain_id) {
  auto &domain_map = get_domain_map();

  auto domain_it = domain_map.find(domain_id);
  if (domain_it != domain_map.end()) {
    return domain_it->second;
  } else {
    throw MessageParsingError("ID: " + std::to_string(domain_id) + " cannot be mapped to known domain.");
  }
}

std::ostream &operator<<(std::ostream &os, const Domain &d) {
  switch (d) {
    case Domain::CORE: os << "CORE";
      break;
    case Domain::SYSTEM: os << "SYSTEM";
      break;
    case Domain::LIBRARY: os << "LIBRARY";
      break;
    case Domain::RESOURCE: os << "RESOURCE";
      break;
    case Domain::STREAM: os << "STREAM";
      break;
  }
  return os;
}

ErrorMessage::ErrorMessage(GstMessage *message) : Message(message) {
  gst_message_parse_error(message, &g_error, &gst_debug_info);

  if (g_error == nullptr) {
    throw MessageParsingError("Could not retrieve GError from message - message does not contain error");
  }
  domain = parse_domain(g_error->domain);
}

ErrorMessage::~ErrorMessage() {
  g_error_free(g_error);
  g_free(gst_debug_info);
}

Domain ErrorMessage::get_domain() const {
  return domain;
}

int ErrorMessage::get_code() const {
  return g_error->code;
}

std::ostream &operator<<(std::ostream &os, const ErrorMessage &message) {
  os << static_cast<const Message &>(message) << " gst_debug_info: " << message.gst_debug_info << " g_error: "
     << message.g_error << " domain: " << message.domain;
  return os;
}

}