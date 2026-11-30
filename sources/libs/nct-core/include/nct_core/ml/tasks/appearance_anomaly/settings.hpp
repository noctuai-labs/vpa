#pragma once

#include "nct_core/serialization.hpp"

namespace nct::ml {

struct AppearanceAnomalySettings {
  float threshold{0.5f};

  bool operator==(const AppearanceAnomalySettings &rhs) const { return threshold == rhs.threshold; }
  bool operator!=(const AppearanceAnomalySettings &rhs) const { return !(rhs == *this); }
};

class AppearanceAnomalySettingsSerializer : public Serializer<AppearanceAnomalySettings> {
 public:
  nlohmann::json to_json(const AppearanceAnomalySettings &item) const override;
  AppearanceAnomalySettings from_json(const nlohmann::json &json_object) const override;
};

}