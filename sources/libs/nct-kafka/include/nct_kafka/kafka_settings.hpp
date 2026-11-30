#pragma once

#include <nct_core/serialization.hpp>
#include <optional>
#include <string>
#include <tuple>

namespace nct {
struct KafkaSettings {
 public:
  std::optional<std::string> bootstrap_servers = {std::nullopt};
  std::optional<std::string> group_id{std::nullopt};
  uint32_t max_retries{3};

  bool operator==(const KafkaSettings &rhs) const {
    return std::tie(bootstrap_servers, group_id, max_retries) ==
           std::tie(rhs.bootstrap_servers, rhs.group_id, rhs.max_retries);
  }
  bool operator!=(const KafkaSettings &rhs) const { return !(*this == rhs); };
};

class KafkaSettingsSerializer : public Serializer<KafkaSettings> {
 public:
  KafkaSettings from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const KafkaSettings &object) const override;
};

}