#include <spdlog/spdlog.h>

#include <utility>
#include "video_processing/gstreamer/callbacks/callback_manager.hpp"

namespace nct::gstreamer {

CallbackID CallbackDataManager::next_callback_id = 0UL;
std::unordered_map<CallbackID, CallbackData *> CallbackDataManager::registered_callbacks_data = {};

CallbackDataManager::CallbackDataManager(CallbackDataManager &&rhs) noexcept:
    owned_callbacks(std::move(rhs.owned_callbacks)) {

}

CallbackDataManager &CallbackDataManager::operator=(CallbackDataManager &&rhs) noexcept {
  owned_callbacks = std::move(owned_callbacks);
  return *this;
}

CallbackDataManager::~CallbackDataManager() {
  for (auto callback_id: std::unordered_set(owned_callbacks)) {
    try {
      remove_callback_data(callback_id);
    } catch (CallbackNotRegisteredError &error) {
      spdlog::error("Failed to unregister callback, id: {}", callback_id);
    }
  }
}

std::pair<CallbackID,
          CallbackData *> CallbackDataManager::register_callback_functor(std::shared_ptr<ICallbackFunctor> callback_functor) {
  auto callback_id = next_callback_id++;

  auto callback_data = new CallbackData();
  callback_data->functor = std::move(callback_functor);

  std::lock_guard lg(mutex);
  registered_callbacks_data.emplace(std::make_pair(callback_id, callback_data));

  owned_callbacks.emplace(callback_id);
  return std::make_pair(callback_id, callback_data);
}

void CallbackDataManager::remove_callback_data(CallbackID callback_id) {
  spdlog::info("Removing callback data");
  std::lock_guard lg(mutex);
  auto callback_data_iterator = registered_callbacks_data.find(callback_id);

  if (callback_data_iterator == registered_callbacks_data.end()) {
    throw CallbackNotRegisteredError("Callback id: " + std::to_string(callback_id));
  }

  auto callback_data = callback_data_iterator->second;
  spdlog::debug("Releasing callback data id: {}, data_ptr: {:p}", callback_id, static_cast<void *>(callback_data));

  registered_callbacks_data.erase(callback_data_iterator);
  owned_callbacks.erase(callback_id);
  delete callback_data;
}

void ACallbackManager::add_native_callback_id_mapping(CallbackID callback_id, GstCallbackID gst_callback_id) {
  if (native_callback_id_mapping.find(callback_id) != native_callback_id_mapping.end()) {
    throw InvalidArgument("Callback with given ID was already registered.");
  }

  native_callback_id_mapping.emplace(
    callback_id, gst_callback_id
  );
}

GstCallbackID ACallbackManager::get_native_callback_id(CallbackID callback_id) {
  auto callback_iterator = native_callback_id_mapping.find(callback_id);

  if (callback_iterator == native_callback_id_mapping.end()) {
    throw InvalidArgument("Callback with given ID does not exist");
  }

  return callback_iterator->second;
}

void ACallbackManager::remove_native_callback_id_mapping(CallbackID callback_id) {
  auto callback_iterator = native_callback_id_mapping.find(callback_id);

  if (callback_iterator == native_callback_id_mapping.end()) {
    throw InvalidArgument("Callback with given ID does not exist");
  }

  native_callback_id_mapping.erase(callback_iterator);
}

CallbackID ACallbackManager::register_callback(const std::shared_ptr<ICallbackFunctor>& callback_functor) {
  validate_provided_functor(callback_functor);

  auto [callback_id, callback_data] = callback_data_manager.register_callback_functor(callback_functor);

  auto gst_callback_id = register_gstreamer_callback(callback_data);
  add_native_callback_id_mapping(callback_id, gst_callback_id);
  return callback_id;
}

void ACallbackManager::remove_callback(CallbackID callback_id) {
  auto native_callback_id = get_native_callback_id(callback_id);
  remove_gstreamer_callback(native_callback_id);

  callback_data_manager.remove_callback_data(callback_id);
  remove_native_callback_id_mapping(callback_id);
}

}