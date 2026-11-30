#include "video_processing/gstreamer/element_factory.hpp"
#include "video_processing/gstreamer/simple_element.hpp"

#include <nct_core/log.hpp>
#include <fmt/format.h>

using namespace nct::gstreamer;
using nct::Log;

constexpr std::string_view LOG_TAG = "ElementFactory";

std::unique_ptr<IElement> ElementFactory::create_element(const std::string_view &factory_name,
                                                         const std::string &element_name) {
  GstElement *element_raw_ptr = nullptr;
  if (element_name.empty()) {
    element_raw_ptr = gst_element_factory_make(factory_name.data(), nullptr);
  } else {
    element_raw_ptr = gst_element_factory_make(factory_name.data(), element_name.c_str());
  }

  if (!element_raw_ptr) {
    Log::error(LOG_TAG, fmt::format("Factory [{}] does not exit.", factory_name));
    throw InvalidFactoryName(factory_name);
  }

  return std::make_unique<ElementReference>(element_raw_ptr);
}

std::unique_ptr<IBinElement> ElementFactory::create_bin(const std::string &element_name) {
  GstElement *bin_element_raw_ptr = nullptr;
  if (element_name.empty()) {
    bin_element_raw_ptr = gst_bin_new(nullptr);
  } else {
    bin_element_raw_ptr = gst_bin_new(element_name.c_str());
  }
  return std::make_unique<SimpleBinElement>(
      std::make_unique<ElementReference>(
          bin_element_raw_ptr
      )
  );
}

bool ElementFactory::exists(const std::string_view &factory_name) {
  auto factory = gst_element_factory_find(factory_name.data());
  if (factory == nullptr) {
    return false;
  }
  gst_object_unref(GST_OBJECT(factory));
  return true;
}

std::map<std::string, int>& get_element_usage_count_map() {
  static std::map<std::string, int> mapping = {};
  return mapping;
}

std::string ElementNameFactory::create(const std::string &component_name) {
  auto& name_usage_count = get_element_usage_count_map();

  auto& usage_count = name_usage_count[component_name];
  return component_name + std::to_string(usage_count++);
}

