#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/element_factory.hpp"

#include <nct_core/log.hpp>
#include <fmt/format.h>

using namespace nct::gstreamer;
using nct::Log;

constexpr std::string_view LOG_TAG = "SimpleElement";

SimpleElement::SimpleElement(const std::string_view &factory_name, const std::string &element_name) {
  element_ptr = ElementFactory::create_element(factory_name, element_name);
}

SimpleElement::SimpleElement(std::unique_ptr<IElement> &&element_ptr) :
    element_ptr(std::move(element_ptr)) {

}

std::shared_ptr<IPad> SimpleElement::get_static_pad(const std::string &pad_name) const {
  return element_ptr->get_static_pad(pad_name);
}

std::shared_ptr<IPad> SimpleElement::get_request_pad(const std::string &pad_name) const {
  return element_ptr->get_request_pad(pad_name);
}

std::string SimpleElement::get_name() const {
  return element_ptr->get_name();
}

GstElement *SimpleElement::get_gst_element_ptr() const {
  return element_ptr->get_gst_element_ptr();
}

void SimpleElement::set_property(const std::string_view &property_name, const std::string &value) {
  element_ptr->set_property(property_name, value);
}

void SimpleElement::set_property(const std::string_view &property_name, bool value) {
  element_ptr->set_property(property_name, value);
}

void SimpleElement::set_property(const std::string_view &property_name, int value) {
  element_ptr->set_property(property_name, value);
}

void SimpleElement::set_property(const std::string_view &property_name, float value) {
  element_ptr->set_property(property_name, value);
}

CallbackID SimpleElement::add_pad_added_callback(std::shared_ptr<IPadAddedCallbackFunctor> pad_added_callback_functor) {
  return element_ptr->add_pad_added_callback(pad_added_callback_functor);
}

void SimpleElement::remove_pad_added_callback(CallbackID callback_id) {
  element_ptr->remove_pad_added_callback(callback_id);
}

void SimpleElement::on_added_to_pipeline(Pipeline &pipeline) {
  element_ptr->on_added_to_pipeline(pipeline);
}

void SimpleElement::on_pad_added_callback(std::function<void(IElement &, IPad &)> on_pad_added) {
  element_ptr->on_pad_added_callback(std::move(on_pad_added));
}

void SimpleElement::start() {
  element_ptr->start();
}

void SimpleElement::stop() {
  element_ptr->stop();
}

void SimpleElement::disable_callbacks() {
  element_ptr->disable_callbacks();
}

SimpleBinElement::SimpleBinElement(const std::string &name) :
    SimpleElement(ElementFactory::create_bin(name)) {
}

SimpleBinElement::SimpleBinElement(std::unique_ptr<IElement> &&element_ptr) :
    SimpleElement(std::move(element_ptr)) {

}

void SimpleBinElement::add_child_element(IElement &child_element) {
  auto bin_element_raw_ptr = get_gst_element_ptr();
  auto child_element_raw_ptr = child_element.get_gst_element_ptr();

  auto element_add_status = gst_bin_add(GST_BIN(bin_element_raw_ptr), child_element_raw_ptr);

  if (!element_add_status) {
    Log::error(LOG_TAG, fmt::format("Failed to add element: {} to bin: {}", child_element.get_name(), get_name()));
    throw ElementAddingError(fmt::format("Failed to add element: {} to bin: {}", child_element.get_name(), get_name()));
  }

  children.emplace_back(
      std::ref(child_element)
  );

  if (parent_pipeline) {
    child_element.on_added_to_pipeline(*parent_pipeline);
  }
}

void SimpleBinElement::remove_child_element(IElement &child_element) {
  auto bin_element_raw_ptr = get_gst_element_ptr();
  auto child_element_raw_ptr = child_element.get_gst_element_ptr();
  gst_element_set_state(child_element_raw_ptr, GST_STATE_NULL);
  auto element_remove_status = gst_bin_remove(GST_BIN(bin_element_raw_ptr), child_element_raw_ptr);

  if (!element_remove_status) {
    const auto msg = fmt::format("Failed to remove element [{}]from bin [{}]", child_element.get_name(), get_name());
    Log::error(LOG_TAG, msg);
    throw ElementRemovingError(msg);
  }
}

std::unique_ptr<IPad> SimpleBinElement::add_ghost_pad(IPad &pad_to_publish, const std::string &name) {
  auto bin_element_raw_ptr = get_gst_element_ptr();
  auto pad_raw_ptr = pad_to_publish.get_gst_pad_ptr();

  std::unique_ptr<IPad> ghost_pad = std::make_unique<PadReference>(
      gst_ghost_pad_new(name.c_str(), pad_raw_ptr)
  );

  auto pad_adding_status = gst_element_add_pad(bin_element_raw_ptr, ghost_pad->get_gst_pad_ptr());

  if (!pad_adding_status) {
    const auto msg = fmt::format("Failed to add ghost pad [{}] to bin [{}]", name, get_name());
    Log::error(LOG_TAG, msg);
    throw PadGhostingError(msg);
  }

  return ghost_pad;
}

void SimpleBinElement::on_added_to_pipeline(Pipeline &pipeline) {
  for (auto child_element : children) {
    child_element.get().on_added_to_pipeline(pipeline);
  }
  parent_pipeline = &pipeline;
}

SimpleSISOElement::SimpleSISOElement(const std::string_view &factory_name, const std::string &name) :
    SimpleElement(factory_name, name) {
  sink_pad = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SINK);
  source_pad = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SOURCE);
}

std::shared_ptr<IPad> SimpleSISOElement::get_source_pad() const {
  return source_pad;
}

std::shared_ptr<IPad> SimpleSISOElement::get_sink_pad() const {
  return sink_pad;
}

PipelineBin::PipelineBin(Pipeline *pipeline, const std::string &name) :
    SimpleBinElement(name),
    pipeline(pipeline) {
  if (pipeline == nullptr) {
    const auto msg = "PipelineBin must have a parent pipeline";
    Log::error(LOG_TAG, msg);
    throw ElementConstructionError(msg);
  }
}

void PipelineBin::add_child_element(IElement &child_element) {
  SimpleBinElement::add_child_element(child_element);
  child_element.on_added_to_pipeline(*pipeline);
}
