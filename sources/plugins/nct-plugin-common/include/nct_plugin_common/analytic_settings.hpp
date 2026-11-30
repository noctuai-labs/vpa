#pragma once
#include <nct_core/plugin/plugin_settings.hpp>
#include <memory>

namespace nct::plugin {

enum class Settings : uint32_t {
  Analytic = 1,
  UseTracker = 2,
};

class SettingsDefinition : public PluginSettingsDefinition {
 public:
  explicit SettingsDefinition(StringProperty analytic_settings, BoolProperty use_tracker)
      : analytic_settings(std::move(analytic_settings)), use_tracker(use_tracker) {}

  StringProperty analytic_settings;
  BoolProperty use_tracker;

  void install(GObjectClass *object_class) const override {
    analytic_settings.install(object_class);
    use_tracker.install(object_class);
  }
};

template <class WorkloadT, class SerializerT>
class SettingsAdapter : public IPluginSettings {
 public:
  explicit SettingsAdapter(std::shared_ptr<WorkloadT> workload) : workload_(std::move(workload)) {
    auto analytic_settings = serializer_.from_json_string(std::string(DEFAULT_ANALYTIC_SETTINGS));
    if (!analytic_settings.has_value()) {
      Log::error("Failed to set default analytic settings for plugin.");
      abort();
    }
    workload_->set_analytic_settings(*analytic_settings);
  }

  static SettingsDefinition get_settings_definition() {
    static auto definition = SettingsDefinition(
        StringProperty(static_cast<uint32_t>(Settings::Analytic), "analytic-settings",
                       "Analytic settings in JSON format - more information can be fund in the docs.",
                       std::string(DEFAULT_ANALYTIC_SETTINGS)),
        BoolProperty(static_cast<uint32_t>(Settings::UseTracker), "use-tracker",
                     "Whether to rely on the tracker in plugin or not.", true));

    return definition;
  }

  void on_settings_change(int id, const GValue *g_value) override {
    auto definition = get_settings_definition();

    switch (id) {
      case static_cast<uint32_t>(Settings::Analytic): {
        auto &property = definition.analytic_settings;
        property.read_gstreamer(g_value);

        auto analytic_settings = serializer_.from_json_string(property.value);
        if (analytic_settings.has_value()) {
          workload_->set_analytic_settings(*analytic_settings);
        } else {
          Log::error("Failed to set default analytic settings for plugin, value: " + property.value);
        }
        break;
      }
      case static_cast<uint32_t>(Settings::UseTracker): {
        auto &property = definition.use_tracker;
        property.read_gstreamer(g_value);

        workload_->set_use_tracker(property.value);
        break;
      }
    }
  }

  void get_value(int id, GValue *g_value) override {
    auto definition = get_settings_definition();

    switch (id) {
      case static_cast<uint32_t>(Settings::Analytic): {
        auto &property = definition.analytic_settings;
        property.set_gstreamer(g_value);
        break;
      }
      case static_cast<uint32_t>(Settings::UseTracker): {
        auto &property = definition.use_tracker;
        property.set_gstreamer(g_value);
        break;
      }
    }
  }

 private:
  std::shared_ptr<WorkloadT> workload_;
  SerializerT serializer_;
  static constexpr std::string_view DEFAULT_ANALYTIC_SETTINGS = "{\"analytics_settings\" : {}}";
};
}