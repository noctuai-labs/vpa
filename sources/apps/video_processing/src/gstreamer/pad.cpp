#include "video_processing/gstreamer/pad.hpp"
#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <gst/gst.h>
#include <magic_enum.hpp>

namespace nct::gstreamer {

constexpr std::string_view LOG_TAG = "ElementPad";

void PadReference::link_to_source(const IPad &src_pad) {
  auto linking_result = gst_pad_link(src_pad.get_gst_pad_ptr(), pad_ptr);

  if (linking_result != GST_PAD_LINK_OK) {
    Log::error(LOG_TAG, fmt::format("Failed to link pads, error code: {}", magic_enum::enum_name(linking_result)));
    throw PadLinkingError("Failed to link elements (Gstreamer error)");
  }
}

PadReference::PadReference(GstPad *pad_ptr)
    : pad_ptr(pad_ptr),
      buffer_probe_callback_manager(BufferProbeCallbackManager(pad_ptr)) {
  if (!pad_ptr) {
    Log::error(LOG_TAG, "Cannot construct valid pad reference from nullptr");
    throw PadConstructionError("Cannot create valid pad from nullptr");
  }
  name = gst_pad_get_name(pad_ptr);
}

GstPad *PadReference::get_gst_pad_ptr() const {
  return pad_ptr;
}

std::string PadReference::get_name() const {
  return name;
}

CallbackID PadReference::add_buffer_probe_callback(std::shared_ptr<IBufferProbeCallbackFunctor> callback_functor) {
  return buffer_probe_callback_manager.register_callback(callback_functor);
}

void PadReference::remove_buffer_probe_callback(CallbackID callback_id) {
  buffer_probe_callback_manager.remove_callback(callback_id);
}

void PadReference::unlink_from_source(const IPad &src_pad) {
  auto unlinking_result = gst_pad_unlink(src_pad.get_gst_pad_ptr(), pad_ptr);

  if (!unlinking_result) {
    Log::error(LOG_TAG, fmt::format("Failed to unlink pads, error code: {}", unlinking_result));
    throw PadLinkingError("Failed to unlink pads (Gstreamer error)");
  }
}

bool PadReference::is_linked() const {
  return gst_pad_is_linked(pad_ptr);
}

bool PadReference::is_video_pad() const {
  return name.rfind("vsrc", 0) == 0;
}

Pad::Pad(GstPad *pad_ptr) : PadReference(pad_ptr) {}

Pad::~Pad() {
  auto pad_ptr = PadReference::get_gst_pad_ptr();
  if (pad_ptr) {
    g_object_unref(G_OBJECT(pad_ptr));
  }
}

}