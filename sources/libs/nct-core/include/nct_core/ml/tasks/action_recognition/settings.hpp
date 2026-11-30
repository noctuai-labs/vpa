#pragma once
#include "nct_core/serialization.hpp"

namespace nct::ml {

struct ActionSettings {
  float threshold;

  bool operator==(const ActionSettings &rhs) const { return std::tie(threshold) == std::tie(rhs.threshold); }
  bool operator!=(const ActionSettings &rhs) const { return !(*this == rhs); }
};

class ActionClassificationSettingsSerializer : public Serializer<ActionSettings> {
 public:
  nlohmann::json to_json(const ActionSettings &item) const override;
  ActionSettings from_json(const nlohmann::json &json_object) const override;
};

}