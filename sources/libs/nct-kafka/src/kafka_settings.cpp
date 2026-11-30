#include "nct_kafka/kafka_settings.hpp"

namespace nct {

const std::string BOOTSTRAP_SERVERS_NAME = "bootstrapServers";
const std::string GROUP_ID_NAME = "groupID";
const std::string MAX_RETRIES_NAME = "maxRetries";

KafkaSettings KafkaSettingsSerializer::from_json(const nlohmann::json &json) const {
  KafkaSettings settings;

  settings.max_retries = json[MAX_RETRIES_NAME];
  settings.group_id = get_basic_optional<std::string>(json, GROUP_ID_NAME);
  settings.bootstrap_servers = get_basic_optional<std::string>(json, BOOTSTRAP_SERVERS_NAME);

  return settings;
}

nlohmann::json KafkaSettingsSerializer::to_json(const KafkaSettings &object) const {
  auto json = nlohmann::json();

  json[MAX_RETRIES_NAME] = object.max_retries;
  json[BOOTSTRAP_SERVERS_NAME] = to_json_basic_optional(object.bootstrap_servers);
  json[GROUP_ID_NAME] = to_json_basic_optional(object.group_id);

  return json;
}

}