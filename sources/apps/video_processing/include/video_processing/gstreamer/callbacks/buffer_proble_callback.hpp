#pragma once
#include "callback_manager.hpp"
#include <nct_core/batch_buffer.hpp>

namespace nct::gstreamer {

class IBufferProbeCallbackFunctor : public ICallbackFunctor {
 public:
  virtual void operator()(GstBuffer* buffer) = 0;
};

class BufferProbeCallbackManager : public ACallbackManager {
 public:
  explicit BufferProbeCallbackManager(GstPad* pad_ptr);

 private:
  GstPad *pad_ptr;

  void validate_provided_functor(const std::shared_ptr<ICallbackFunctor> &callback_functor) override;
  [[nodiscard]] GstCallbackID register_gstreamer_callback(CallbackData *data) override;
  void remove_gstreamer_callback(GstCallbackID gst_callback_id) override;

  static GstPadProbeReturn gst_pad_buffer_callback(GstPad* pad_ptr, GstPadProbeInfo *info, void* data);
};

}