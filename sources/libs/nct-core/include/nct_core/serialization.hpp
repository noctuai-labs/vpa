#pragma once
#include <string>
#include "exceptions.hpp"

#include "nct_json/json.hpp"
#include "nct_core/log.hpp"

namespace nct {

template <typename T>
class Serializer {
 public:
  virtual ~Serializer() = default;

  std::optional<T> from_json_string(const std::string& json_content) const {
    try {
      auto json_object = nlohmann::json::parse(json_content);
      return from_json(json_object);
    } catch (const nlohmann::json::parse_error& error) {
      Log::error("JSON invalid content: [" + std::string(error.what()) + "]");
    } catch (const nlohmann::json::out_of_range& error) {
      Log::error("JSON does not contain property: [" + std::string(error.what()) + "]");
    } catch (const nlohmann::json::type_error& error) {
      Log::error("JSON type error. Could not parse. [" + std::string(error.what()) + "]");
    } catch (const TypeError& error) {
      Log::error("JSON type error. Could not parse. [" + std::string(error.what()) + "]");
    }

    return std::nullopt;
  }

  std::string to_json_string(const T& object) const { return to_json(object).dump(); }

  virtual T from_json(const nlohmann::json& json) const = 0;
  virtual nlohmann::json to_json(const T& object) const = 0;

  template <typename ReadT>
  static std::optional<ReadT> get_basic_optional(const nlohmann::json& json, const std::string& name) {
    if (!json.contains(name) || json.at(name).is_null()) {
      return std::nullopt;
    }

    return json.at(name).get<ReadT>();
  }

  template <class WriteT>
  static nlohmann::json to_json_basic_optional(const std::optional<WriteT>& v) {
    if (!v.has_value()) {
      return nullptr;
    }
    return nlohmann::json(v.value());
  }
};

}