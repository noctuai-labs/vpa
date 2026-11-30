#include "video_processing/gstreamer/callbacks/pad_added_callback.hpp"
#include "video_processing/gstreamer/element.hpp"

namespace nct::gstreamer {
const auto PAD_ADDED_SIGNAL_NAME = "pad-added";

PadAddedCallbackManager::PadAddedCallbackManager(GstElement *element_ptr) : element_ptr(element_ptr) {}

void PadAddedCallbackManager::validate_provided_functor(const std::shared_ptr<ICallbackFunctor> &callback_functor) {
  if (std::dynamic_pointer_cast<IPadAddedCallbackFunctor>(callback_functor) == nullptr) {
    throw InvalidCallbackFunctor("Expected PadAddedCallbackFunctor");
  }
}

GstCallbackID PadAddedCallbackManager::register_gstreamer_callback(CallbackData *data) {
  return g_signal_connect(element_ptr, PAD_ADDED_SIGNAL_NAME, G_CALLBACK(gst_pad_added_callback),
                          static_cast<void *>(data));
}

void PadAddedCallbackManager::remove_gstreamer_callback(GstCallbackID gst_callback_id) {
  g_signal_handler_disconnect(element_ptr, gst_callback_id);
}

void PadAddedCallbackManager::gst_pad_added_callback(GstElement *self_element, GstPad *new_pad, void *data) {
  Log::debug("Gst pad added callback called");

  auto callback_data = static_cast<CallbackData *>(data);
  auto &callback_functor = dynamic_cast<IPadAddedCallbackFunctor &>(*callback_data->functor);

  auto element = ElementReference(self_element);
  auto added_pad = PadReference(new_pad);
  callback_functor(element, added_pad);
}
}