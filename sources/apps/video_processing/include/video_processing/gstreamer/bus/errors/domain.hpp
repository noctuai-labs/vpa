#pragma once
#include <gst/gst.h>
#include "../message.hpp"
#include <ostream>

namespace nct::gstreamer::bus {

enum class Domain {
  CORE,
  SYSTEM,
  LIBRARY,
  RESOURCE,
  STREAM
};

std::ostream &operator<<(std::ostream &os, const Domain &d);

class ErrorMessage : public Message {
 public:
  explicit ErrorMessage(GstMessage *message);
  ~ErrorMessage() override;

  [[nodiscard]] Domain get_domain() const;
  [[nodiscard]] int get_code() const;

  friend std::ostream &operator<<(std::ostream &os, const ErrorMessage &message);
 private:
  gchar *gst_debug_info = nullptr;
  GError *g_error = nullptr;
  Domain domain;
};

}