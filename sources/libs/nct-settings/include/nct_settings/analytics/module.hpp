#pragma once
#include <set>
#include <string>
#include <tuple>
#include <map>
#include <nct_core/serialization.hpp>
#include <nct_core/log.hpp>
#include <nct_core/utils/uuid.hpp>

namespace nct::settings {

using EnabledStreams = std::set<std::string, std::less<>>;

template <typename T>
using StreamAnalyticsMap = std::map<std::string, T>;

template <typename T>
class Module {
 public:
  explicit Module(const StreamAnalyticsMap<T> &analytic_settings = StreamAnalyticsMap<T>())
      : analytic_settings_(analytic_settings) {
    std::transform(analytic_settings.begin(), analytic_settings.end(),
                   std::inserter(enabled_streams_, enabled_streams_.end()),
                   [](const auto &pair) { return pair.first; });
  }

  bool operator==(const Module &rhs) const { return std::tie(analytic_settings_) == std::tie(rhs.analytic_settings_); }

  bool operator!=(const Module &rhs) const { return !(rhs == *this); }

  bool is_stream_enabled(const UUID &stream_id) const { return analytic_settings_.contains(stream_id); }
  const EnabledStreams &get_enabled_streams() const { return enabled_streams_; }

  const T &at(const std::string &stream_uuid) const { return analytic_settings_.at(stream_uuid); }
  const StreamAnalyticsMap<T> &get_all() const { return analytic_settings_; };

  void enable(const UUID &stream_id, const T &settings) { analytic_settings_[stream_id] = settings; }

  void disable(const UUID &stream_id) { analytic_settings_.erase(stream_id); }

  uint32_t get_num_of_enabled_streams() const { return static_cast<uint32_t>(analytic_settings_.size()); }

 private:
  StreamAnalyticsMap<T> analytic_settings_;
  EnabledStreams enabled_streams_;
};

class EnabledStreamSerializer : public Serializer<EnabledStreams> {
 public:
  EnabledStreams from_json(const nlohmann::json &json) const override {
    auto enabled_streams = EnabledStreams();
    for (const auto &item : json) {
      enabled_streams.emplace(item);
    }
    return enabled_streams;
  }

  nlohmann::json to_json(const EnabledStreams &object) const override {
    auto json = nlohmann::json::array();
    for (auto stream_uuid : object) {
      json.push_back(stream_uuid);
    }
    return json;
  }
};

template <typename T, typename SettingsSerializerT>
class ModuleSerializer : public Serializer<Module<T>> {
 public:
  typedef Module<T> SettingsT;

  nlohmann::json to_json(const Module<T> &item) const override {
    auto json = nlohmann::json();
    const auto &analytics_settings = item.get_all();

    json[ANALYTIC_SETTINGS_FIELD_NAME] = [this](const StreamAnalyticsMap<T> &analytics_settings) {
      auto analytics_settings_json = nlohmann::json::object();

      for (auto &[stream_uuid, settings] : analytics_settings) {
        analytics_settings_json[stream_uuid] = settings_serializer_.to_json(settings);
      }
      return analytics_settings_json;
    }(analytics_settings);

    return json;
  }

  Module<T> from_json(const nlohmann::json &json_object) const override {
    auto analytic_settings = [this](const nlohmann::json &analytics_settings_json) {
      auto analytic_settings_ = StreamAnalyticsMap<T>();
      for (const auto &[key, val] : analytics_settings_json.items()) {
        analytic_settings_[key] = settings_serializer_.from_json(val);
      }
      return analytic_settings_;
    }(json_object.at(ANALYTIC_SETTINGS_FIELD_NAME));

    return Module<T>(analytic_settings);
  }

 private:
  static constexpr std::string_view LOG_TAG = "SettingsModuleSerializer";
  static constexpr std::string_view ANALYTIC_SETTINGS_FIELD_NAME = "analytics_settings";

  SettingsSerializerT settings_serializer_;
};

}