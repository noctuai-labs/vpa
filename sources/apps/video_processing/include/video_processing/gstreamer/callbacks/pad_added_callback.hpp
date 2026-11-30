#pragma once
#include "callback_manager.hpp"

namespace nct::gstreamer {

class IElement;
class IPad;

class IPadAddedCallbackFunctor : public ICallbackFunctor {
 public:
  ~IPadAddedCallbackFunctor() override = default;
  virtual void operator()(IElement& element, IPad& added_pad) = 0;
};

class PadAddedCallbackManager : public ACallbackManager {
 public:
  explicit PadAddedCallbackManager(GstElement* element_ptr);

 private:
  GstElement *element_ptr;

  void validate_provided_functor(const std::shared_ptr<ICallbackFunctor> &callback_functor) override;
  GstCallbackID register_gstreamer_callback(CallbackData *data) override;
  void remove_gstreamer_callback(GstCallbackID gst_callback_id) override;

  static void gst_pad_added_callback(GstElement *self_element, GstPad *new_pad, void *data);
};
}