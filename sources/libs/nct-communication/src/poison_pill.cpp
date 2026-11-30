#include "nct_communication/poison_pill.hpp"

namespace nct::communication {

constexpr std::string_view APP_UUID_FIELD_NAME = "appID";

PoisonPill PoisonPillSerializer::from_json(const nlohmann::json &json) const {
  return PoisonPill{json.at(APP_UUID_FIELD_NAME)};
}

nlohmann::json PoisonPillSerializer::to_json(const PoisonPill &object) const {
  auto json = nlohmann::json();
  json[APP_UUID_FIELD_NAME] = object.app_uuid;
  return json;
}

}