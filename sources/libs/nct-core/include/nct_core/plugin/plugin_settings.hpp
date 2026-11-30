#pragma once

#include <glib-object.h>
#include "property.hpp"

namespace nct::plugin {

class IPluginSettings {
 public:
  virtual ~IPluginSettings() = default;

  virtual void on_settings_change(int id, const GValue* g_value) = 0;
  virtual void get_value(int id, GValue *g_value) = 0;
};

class PluginSettingsDefinition {
 public:
  virtual ~PluginSettingsDefinition() = default;
  virtual void install(GObjectClass *object_class) const = 0;
};
}