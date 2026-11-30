#include <spdlog/spdlog.h>
#include "video_processing/gstreamer/callbacks/buffer_proble_callback.hpp"

namespace nct::gstreamer {

BufferProbeCallbackManager::BufferProbeCallbackManager(GstPad *pad_ptr) : pad_ptr(pad_ptr) {}

void BufferProbeCallbackManager::validate_provided_functor(const std::shared_ptr<ICallbackFunctor> &callback_functor) {
  if (std::dynamic_pointer_cast<IBufferProbeCallbackFunctor>(callback_functor) == nullptr) {
    throw InvalidCallbackFunctor("Expected BufferProbeCallbackFunctor");
  }
}

GstCallbackID BufferProbeCallbackManager::register_gstreamer_callback(CallbackData *data) {
  return gst_pad_add_probe(
      pad_ptr,
      GST_PAD_PROBE_TYPE_BUFFER,
      gst_pad_buffer_callback,
      static_cast<void *>(data),
      nullptr
  );
}

void BufferProbeCallbackManager::remove_gstreamer_callback(GstCallbackID gst_callback_id) {
  if (GST_IS_PAD(pad_ptr)) {
    gst_pad_remove_probe(pad_ptr, gst_callback_id);
  }
}

GstPadProbeReturn BufferProbeCallbackManager::gst_pad_buffer_callback(GstPad *pad_ptr,
                                                                      GstPadProbeInfo *info,
                                                                      void *data) {
  auto callback_data = static_cast<CallbackData *>(data);
  auto &callback_functor = dynamic_cast<IBufferProbeCallbackFunctor &>(*callback_data->functor);

  auto gst_buffer = gst_pad_probe_info_get_buffer(info);
  callback_functor(gst_buffer);

  return GST_PAD_PROBE_OK;
}

}
