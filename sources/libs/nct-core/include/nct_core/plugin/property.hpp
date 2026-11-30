#pragma once

#include <glib-object.h>
#include <string>

namespace nct::plugin {

// ID must be greater than 1
class AProperty {
 public:
  AProperty(int id, std::string name, std::string description);
  virtual ~AProperty() = default;

  int id;
  std::string name;
  std::string description;

  virtual void install(GObjectClass *object_class) const = 0;
  virtual void read_gstreamer(const GValue *g_value) = 0;
  virtual void set_gstreamer(GValue *g_value) = 0;
};

class StringProperty : AProperty {
 public:
  explicit StringProperty(int id, std::string name, std::string description, const std::string &default_value) noexcept;

  std::string value;
  std::string default_value;

  void install(GObjectClass *object_class) const override;
  void read_gstreamer(const GValue *g_value) override;
  void set_gstreamer(GValue *g_value) override;
};

class BoolProperty : AProperty {
 public:
  explicit BoolProperty(int id, std::string name, std::string description, bool default_value);

  bool value;
  bool default_value;

  void install(GObjectClass *object_class) const override;
  void read_gstreamer(const GValue *g_value) override;
  void set_gstreamer(GValue *g_value) override;
};
};