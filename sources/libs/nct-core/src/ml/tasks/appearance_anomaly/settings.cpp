#include "nct_core/ml/tasks/appearance_anomaly/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view THRESHOLD_FIELD_NAME = "threshold";
}

nlohmann::json AppearanceAnomalySettingsSerializer::to_json(const AppearanceAnomalySettings &item) const {
  auto json = nlohmann::json();
  json[THRESHOLD_FIELD_NAME] = item.threshold;
  return json;
}

AppearanceAnomalySettings AppearanceAnomalySettingsSerializer::from_json(const nlohmann::json &json_object) const {
  AppearanceAnomalySettings result;
  result.threshold = json_object.at(THRESHOLD_FIELD_NAME);

  return result;
}

}
