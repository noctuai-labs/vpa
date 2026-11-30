#include "video_processing/gstreamer/element.hpp"

#include <utility>
#include <fmt/format.h>

#include <nct_core/log.hpp>

using namespace nct::gstreamer;

constexpr std::string_view LOG_TAG = {"GST_ELEMENT"};

class DefaultPadAddedCallback : public IPadAddedCallbackFunctor {
 public:
  explicit DefaultPadAddedCallback(std::function<void(IElement &, IPad &)> on_pad_added) :
      on_pad_added(std::move(on_pad_added)) {};

  void operator()(IElement &element, IPad &added_pad) override {
    on_pad_added(element, added_pad);
  }

 private:
  std::function<void(IElement &, IPad &)> on_pad_added;
};

ElementReference::ElementReference(GstElement *element_ptr)
    : element_ptr(element_ptr), pad_added_callback_manager(element_ptr) {
  if (!element_ptr) {
    Log::error(LOG_TAG, "Cannot construct valid element reference from nullptr");
    throw ElementConstructionError("Cannot create valid element from nullptr");
  }
  name = gst_element_get_name(element_ptr);
}

std::shared_ptr<IPad> ElementReference::get_static_pad(const std::string &pad_name) const {
  Log::debug(LOG_TAG, fmt::format("Retrieving static pad [{}] of element: {}", pad_name, name));

  auto raw_pad_ptr = gst_element_get_static_pad(element_ptr, pad_name.c_str());
  if (!raw_pad_ptr) {
    Log::error(LOG_TAG, fmt::format("Element: [{}] does not have static pad: [{}]", get_name(), pad_name));
    throw PadNotFoundError(fmt::format("Element [{}] does not have static pad [{}]", get_name(), pad_name));
  }
  return std::make_unique<Pad>(raw_pad_ptr);
}

std::shared_ptr<IPad> ElementReference::get_request_pad(const std::string &pad_name) const {
  Log::debug(LOG_TAG, fmt::format("Retrieving request pad [{}] of element: {}", pad_name, name));

  auto raw_pad_ptr = gst_element_get_request_pad(element_ptr, pad_name.c_str());
  if (!raw_pad_ptr) {
    Log::error(LOG_TAG, fmt::format("Element: [{}] does not have request pad: [{}]", get_name(), pad_name));
    throw PadNotFoundError(fmt::format("Element: [{}] does not have request pad: [{}]", get_name(), pad_name));
  }
  return std::make_unique<Pad>(raw_pad_ptr);
}

std::string ElementReference::get_name() const {
  return name;
}

GstElement *ElementReference::get_gst_element_ptr() const {
  return element_ptr;
}

void ElementReference::set_property(const std::string_view &property_name, const std::string &value) {
  Log::debug(LOG_TAG, fmt::format("Setting property: {} for element: {}, value: {}", property_name, name, value));
  g_object_set(G_OBJECT (element_ptr), property_name.data(), value.c_str(), nullptr);
}

void ElementReference::set_property(const std::string_view &property_name, float value) {
  Log::debug(LOG_TAG, fmt::format("Setting property: {} for element: {}, value: {}", property_name, name, value));
  g_object_set(G_OBJECT (element_ptr), property_name.data(), value, nullptr);
}

void ElementReference::set_property(const std::string_view &property_name, bool value) {
  Log::debug(LOG_TAG, fmt::format("Setting property: {} for element: {}, value: {}", property_name, name, value));
  g_object_set(G_OBJECT (element_ptr), property_name.data(), value, nullptr);
}

void ElementReference::set_property(const std::string_view &property_name, int value) {
  Log::debug(LOG_TAG, fmt::format("Setting property: {} for element: {}, value: {}", property_name, name, value));
  g_object_set(G_OBJECT (element_ptr), property_name.data(), value, nullptr);
}

CallbackID ElementReference::add_pad_added_callback(std::shared_ptr<IPadAddedCallbackFunctor> pad_added_callback_functor) {
  return pad_added_callback_manager.register_callback(pad_added_callback_functor);
}

void ElementReference::remove_pad_added_callback(CallbackID callback_id) {
  return pad_added_callback_manager.remove_callback(callback_id);
}

void ElementReference::disable_callbacks() {
  if (pad_added_callback_id != UNUSED_CALLBACK_ID) {
    pad_added_callback_manager.remove_callback(pad_added_callback_id);
  }
}

void ElementReference::on_added_to_pipeline(Pipeline &pipeline) {

}

void ElementReference::on_pad_added_callback(std::function<void(IElement &, IPad &)> on_pad_added) {
  pad_added_callback_id = add_pad_added_callback(
      std::make_shared<DefaultPadAddedCallback>(std::move(on_pad_added))
  );
}

void ElementReference::stop() {
  Log::debug(LOG_TAG, fmt::format("Stopping element: {}", name));
  auto state_return = gst_element_set_state(element_ptr, GST_STATE_NULL);

  if (state_return == GST_STATE_CHANGE_FAILURE) {
    Log::error(LOG_TAG, fmt::format("Failed to stop the element [{}]", name));
    throw ElementChangeStateError(fmt::format("Failed to stop the {} element", name));
  }
  Log::debug(LOG_TAG, fmt::format("Stopped element: {}", name));
}

void ElementReference::start() {
  Log::debug(LOG_TAG, fmt::format("Starting element: {}", name));
  auto state_return = gst_element_set_state(element_ptr, GST_STATE_PLAYING);

  if (state_return == GST_STATE_CHANGE_FAILURE) {
    Log::error(LOG_TAG, fmt::format("Failed to start the element [{}]", name));
    throw ElementChangeStateError(fmt::format("Failed to start the {} element", name));
  }
}
