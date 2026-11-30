#include "video_processing/gstreamer/bus/event.hpp"
#include <nct_core/log.hpp>
#include <nct_core/utils/env.hpp>

#include <fmt/format.h>
#include <fmt/ostream.h>
#include <cstdlib>
#include <thread>

namespace nct::gstreamer::bus {

constexpr std::string_view LOG_TAG = "EventDispatcher";

void EventDispatcher::on_bus_event(GstBus *bus, GstMessage *message) {
  auto element_name = message->src->name;

  auto listener_it = registered_listeners.find(element_name);
  if (listener_it != registered_listeners.end()) {
    auto &listener = *(listener_it->second);
    listener(message);
  } else {
    Log::debug(LOG_TAG, fmt::format("No listener was registered for message [source: {}]", element_name));
    default_listener_(message);
  }
}

void EventDispatcher::register_callback(const std::string &source_name, std::shared_ptr<EventListener> listener) {
  if (registered_listeners.find(source_name) != registered_listeners.end()) {
    throw ListenerAlreadyRegistered(fmt::format("Already got listener for element named {}.", source_name));
  }

  registered_listeners.emplace(std::make_pair(source_name, std::move(listener)));
}

EventType utils::get_message_event_type(GstMessage *message) {
  switch (message->type) {
    case GST_MESSAGE_ERROR:
      return EventType::ERROR;
    case GST_MESSAGE_WARNING:
      return EventType::WARNING;
    case GST_MESSAGE_STATE_CHANGED:
      return EventType::STATE_CHANGED;
    case GST_MESSAGE_EOS:
      return EventType::END_OF_STREAM;
    case GST_MESSAGE_PROGRESS:
      return EventType::PROGRESS;
    case GST_MESSAGE_QOS:
      return EventType::QOS;
    default:
      return EventType::OTHER;
  }
}

void EventListener::operator()(GstMessage *message) {
  if (message == nullptr) {
    Log::warn(LOG_TAG, "Received empty null message. Skipping");
    return;
  }

  auto event_type = utils::get_message_event_type(message);

  switch (event_type) {
    case EventType::ERROR: {
      on_error(ErrorMessage(message));
    } break;
    case EventType::WARNING: {
      on_warning(WarningMessage(message));
    } break;
    case EventType::END_OF_STREAM: {
      on_end_of_stream(Message(message));
    } break;
    case EventType::STATE_CHANGED: {
      on_status_changed(StatusChangedMessage(message));
    } break;
    case EventType::PROGRESS: {
      on_progress_event(ProgressMessage(message));
    } break;
    case EventType::QOS: {
      Log::debug(LOG_TAG, fmt::format("QOS message from: {}", message->src->name));
      break;
    }
    case EventType::OTHER: {
      Log::debug(LOG_TAG,
                 fmt::format("Received unrecognized message type: {} from: {}", message->type, message->src->name));
    } break;
  }
}

void EventListener::on_error(const ErrorMessage &error) {
  Log::debug(LOG_TAG, fmt::format("On error: {}", error));

  auto domain = error.get_domain();

  if (domain == Domain::RESOURCE) {
    on_resource_error(ResourceError(error));
  } else {
    Log::error(LOG_TAG, "Handle error, which is not the resource type");
  }
}

void EventListener::on_warning(const WarningMessage &warning) {
  Log::warn(LOG_TAG, fmt::format("Received : {}", warning));
}

void EventListener::on_end_of_stream(const Message &message) {
  Log::info(LOG_TAG, fmt::format("On end of stream, element: {}", message.get_source_element()->get_name()));
}

void EventListener::on_progress_event(const ProgressMessage &message) {
  Log::debug(LOG_TAG, fmt::format("Received progress message: {}", message));
}

void EventListener::on_resource_error(const ResourceError &error) {
  // By default do nothing
}

void EventListener::on_status_changed(const StatusChangedMessage &message) {
  Log::debug(LOG_TAG, fmt::format("On Status changed: {}", message));
}

void OfflineModeEventListener::on_end_of_stream(const Message &message) {
  EventListener::on_end_of_stream(message);
  Log::info(LOG_TAG,
            fmt::format("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"));
  Log::info(LOG_TAG,
            fmt::format("Analysis of all movies in VPA offline mode finished successfully, the app will exit"));
  Log::info(LOG_TAG,
            fmt::format("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"));

  const int default_wait_time{3};
  const auto wait_time = datetime::Seconds(EnvProvider::get("VPA_OFFLINE_AUTOMATIC_EXIT_DELAY_SEC", default_wait_time));
  std::this_thread::sleep_for(wait_time);
  exit(EXIT_SUCCESS);
}

}