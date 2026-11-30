#pragma once
#include <type_traits>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <mutex>

#include "gst/gst.h"
#include "nct_core/exceptions.hpp"

namespace nct::gstreamer {

using CallbackID = unsigned long;
using GstCallbackID = unsigned long;
constexpr CallbackID UNUSED_CALLBACK_ID = 0UL;

/**
 * The base class for the functor objects, those are required for the storage
 * to give them a common type.
 */
class ICallbackFunctor {
 public:
  virtual ~ICallbackFunctor() = default;
};

struct CallbackData {
  std::shared_ptr<ICallbackFunctor> functor;
};

class CallbackDataManager {
 public:
  CallbackDataManager() = default;
  CallbackDataManager(CallbackDataManager &&rhs) noexcept;
  CallbackDataManager(const CallbackDataManager &rhs) = delete;
  CallbackDataManager &operator=(CallbackDataManager &&rhs) noexcept;
  CallbackDataManager &operator=(const CallbackDataManager &rhs) = delete;
  ~CallbackDataManager();

  std::pair<CallbackID,
            CallbackData *> register_callback_functor(std::shared_ptr<ICallbackFunctor> callback_functor);
  void remove_callback_data(CallbackID callback_id);

 private:
  std::mutex mutex;
  std::unordered_set<CallbackID> owned_callbacks = {};

  static CallbackID next_callback_id;
  static std::unordered_map<CallbackID, CallbackData *> registered_callbacks_data;
};

class ACallbackManager {
 public:
  virtual ~ACallbackManager() = default;

  [[nodiscard]] CallbackID register_callback(const std::shared_ptr<ICallbackFunctor> &callback_functor);
  void remove_callback(CallbackID callbackID);

 protected:
  virtual void validate_provided_functor(const std::shared_ptr<ICallbackFunctor> &callback_functor) = 0;
  virtual GstCallbackID register_gstreamer_callback(CallbackData *data) = 0;
  virtual void remove_gstreamer_callback(GstCallbackID gst_callback_id) = 0;

 private:
  std::unordered_map<CallbackID, GstCallbackID> native_callback_id_mapping;
  CallbackDataManager callback_data_manager;

  void remove_native_callback_id_mapping(CallbackID callback_id);
  void add_native_callback_id_mapping(CallbackID callback_id, GstCallbackID gst_callback_id);
  [[nodiscard]] GstCallbackID get_native_callback_id(CallbackID callback_id);
};

class CallbackNotRegisteredError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class InvalidCallbackFunctor : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class CallbackAlreadyExists : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};
}