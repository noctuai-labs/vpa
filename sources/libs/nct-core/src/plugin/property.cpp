#include "nct_core/plugin/property.hpp"

#include <utility>
#include <glib-object.h>

namespace nct::plugin {

AProperty::AProperty(int id, std::string name, std::string description)
    : id(id), name(std::move(name)), description(std::move(description)) {}

StringProperty::StringProperty(int id, std::string name, std::string description,
                               const std::string &default_value) noexcept
    : AProperty(id, std::move(name), std::move(description)), default_value(default_value), value(default_value) {}

void StringProperty::install(GObjectClass *object_class) const {
  g_object_class_install_property(object_class, id,
                                  g_param_spec_string(name.c_str(), name.c_str(), description.c_str(),
                                                      default_value.c_str(), (GParamFlags)(G_PARAM_READWRITE)));
}

void StringProperty::read_gstreamer(const GValue *g_value) { value = std::string(g_value_get_string(g_value)); }

void StringProperty::set_gstreamer(GValue *g_value) { g_value_set_string(g_value, value.c_str()); }

BoolProperty::BoolProperty(int id, std::string name, std::string description, bool default_value)
    : AProperty(id, std::move(name), std::move(description)), default_value(default_value), value(default_value) {}

void BoolProperty::install(GObjectClass *object_class) const {
  g_object_class_install_property(object_class, id,
                                  g_param_spec_boolean(name.c_str(), name.c_str(), description.c_str(), default_value,
                                                       (GParamFlags)(G_PARAM_READWRITE)));
}

void BoolProperty::read_gstreamer(const GValue *g_value) { value = g_value_get_boolean(g_value); }

void BoolProperty::set_gstreamer(GValue *g_value) { g_value_set_boolean(g_value, value); }

}
