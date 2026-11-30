#pragma once

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/pad.hpp"
#include "video_processing/gstreamer/simple_element.hpp"

#include <memory>
#include <string>
#include <optional>
#include <gst/gst.h>

namespace nct::gstreamer {

enum class QueueLeakyType {
  None,
  Upstream,
  Downstream
};

class Queue : public SimpleSISOElement {
 public:
  explicit Queue(const std::string &name = "",
                 std::optional<int> max_buffers = std::nullopt,
                 QueueLeakyType leaky_type = QueueLeakyType::None) :
      SimpleSISOElement(factory_name, name) {
    if (max_buffers) {
      set_max_buffers(*max_buffers);
      set_leaky_type(leaky_type);
    } else {
      set_leaky_type(QueueLeakyType::None);
    }
  }

  static constexpr std::string_view factory_name = "queue";
 private:
  static constexpr std::string_view OPTION_MAX_BUFFERS = "max-size-buffers";
  static constexpr std::string_view OPTION_NAME_LEAKY = "leaky";
  static constexpr std::string_view OPTION_NAME_FLUSH_ON_EOS = "flush-on-eos";
  const static int OPTION_LEAKY_NO = 0;
  const static int OPTION_LEAKY_UPSTREAM = 1;
  const static int OPTION_LEAKY_DOWNSTREAM = 2;

  int get_leaky_type_value(QueueLeakyType type) {
    switch (type) {
      case QueueLeakyType::None: return OPTION_LEAKY_NO;
      case QueueLeakyType::Upstream: return OPTION_LEAKY_UPSTREAM;
      case QueueLeakyType::Downstream: return OPTION_LEAKY_DOWNSTREAM;
      default: throw InvalidArgument("Invalid queue type [" + std::to_string(static_cast<int>(type)) + "].");
    }
  }
  void set_leaky_type(QueueLeakyType type) {
    auto leaky_value = get_leaky_type_value(type);
    Log::info("Queue", "Setting " + element_ptr->get_name() + " leaky type: " + std::to_string(leaky_value));

    g_object_set(element_ptr->get_gst_element_ptr(),
                 OPTION_NAME_LEAKY.data(),
                 leaky_value,
                 nullptr);
  }

  void set_max_buffers(int max_buffers) {
    Log::info("Queue", "Setting " + element_ptr->get_name() + " max buffers: " + std::to_string(max_buffers));
    g_object_set(element_ptr->get_gst_element_ptr(),
                 OPTION_MAX_BUFFERS.data(),
                 max_buffers,
                 nullptr);
  }
};

class BufferQueue : public SimpleSISOElement {
 public:
  BufferQueue() : SimpleSISOElement(factory_name) {
    g_object_set(element_ptr->get_gst_element_ptr(),
                 "min-threshold-buffers",
                 15,
                 nullptr);
  }

  static constexpr std::string_view factory_name = "queue";
};
}