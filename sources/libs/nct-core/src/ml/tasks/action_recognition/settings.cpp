#include "nct_core/ml/tasks/action_recognition/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view THRESHOLD_FIELD_NAME = "threshold";
}

nlohmann::json ActionClassificationSettingsSerializer::to_json(const ActionSettings &item) const {
  auto json = nlohmann::json();
  json[THRESHOLD_FIELD_NAME] = item.threshold;
  return json;
}

ActionSettings ActionClassificationSettingsSerializer::from_json(const nlohmann::json &json_object) const {
  ActionSettings action;
  action.threshold = json_object.at(THRESHOLD_FIELD_NAME);
  return action;
}

}