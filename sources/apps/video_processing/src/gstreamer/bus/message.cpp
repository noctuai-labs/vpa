#include "video_processing/gstreamer/bus/message.hpp"
#include <ostream>
using namespace nct::gstreamer::bus;
using nct::gstreamer::IElement;

Message::Message(GstMessage *gst_message) :
    element(std::make_shared<ElementReference>(GST_ELEMENT(gst_message->src))) {

}

std::shared_ptr<IElement> Message::get_source_element() const {
  return element;
}

std::ostream &nct::gstreamer::bus::operator<<(std::ostream &os, const Message &m) {
  os << "Message (source: " << m.element->get_name() << ")";
  return os;
}
