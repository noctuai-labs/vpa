#pragma once
#include <gst/gst.h>
#include <unordered_map>
#include <memory>
#include "errors.hpp"
#include "message.hpp"
#include "status_changed.hpp"
#include "warning.hpp"
#include "progress_message.hpp"
#include "qos_message.hpp"
#include "video_processing/utils.hpp"

namespace nct::gstreamer::bus {

enum class EventType { OTHER, ERROR, WARNING, STATE_CHANGED, END_OF_STREAM, PROGRESS, QOS };

namespace utils {
EventType get_message_event_type(GstMessage* message);
}

class EventListener {
 public:
  virtual ~EventListener() = default;

  virtual void operator()(GstMessage* message);
  virtual void on_error(const ErrorMessage& error);
  virtual void on_resource_error(const ResourceError& error);
  virtual void on_status_changed(const StatusChangedMessage& message);
  virtual void on_warning(const WarningMessage& warning);
  virtual void on_end_of_stream(const Message& message);
  virtual void on_progress_event(const ProgressMessage& message);
};

class OfflineModeEventListener : public EventListener {
 public:
  virtual ~OfflineModeEventListener() = default;

  virtual void on_end_of_stream(const Message& message) override;
};

class EventDispatcher {
 public:
  void on_bus_event(GstBus* bus, GstMessage* message);
  void register_callback(const std::string& source_name, std::shared_ptr<EventListener> listener);

 private:
  std::unordered_map<std::string, std::shared_ptr<EventListener>> registered_listeners{};
  EventListener default_listener_;
};

class ListenerAlreadyRegistered : public PipelineError {
 public:
  using PipelineError::PipelineError;
};
}