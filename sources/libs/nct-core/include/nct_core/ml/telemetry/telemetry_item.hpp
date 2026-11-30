#pragma once
#include <nct_core/serialization.hpp>

namespace nct::ml {

template <typename TelemetryT, typename SettingsT>
struct TelemetryItem {
  TelemetryT value;
  std::optional<SettingsT> settings;

  bool operator==(const TelemetryItem &rhs) const { return value == rhs.value && settings == rhs.settings; }
  bool operator!=(const TelemetryItem &rhs) const { return !(rhs == *this); }
};

template <typename ItemT, typename ValueSerializerT, typename SettingsSerializerT>
class TelemetryItemSerializer : public Serializer<ItemT> {
 public:
  ItemT from_json(const nlohmann::json &json) const override {
    ItemT item{value_serializer_.from_json(json.at("value")), settings_serializer_.from_json(json.at("settings"))};

    return item;
  }

  nlohmann::json to_json(const ItemT &object) const override {
    nlohmann::json json;

    json["value"] = value_serializer_.to_json(object.value);
    if (object.settings.has_value()) {
      json["settings"] = settings_serializer_.to_json(*object.settings);
    } else {
      json["settings"] = nullptr;
    }

    return json;
  }

 private:
  ValueSerializerT value_serializer_;
  SettingsSerializerT settings_serializer_;
};

}