#include "message.hpp"
#include <ostream>

namespace nct::gstreamer::bus {

class WarningMessage : public Message {
 public:
  explicit WarningMessage(GstMessage* message);
  ~WarningMessage() override;

  friend std::ostream& operator<<(std::ostream& os, const WarningMessage& w);
 private:
  GError* error = nullptr;
  gchar* debug_string = nullptr;
};

}