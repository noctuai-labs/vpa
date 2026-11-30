#include "nct_core/ml/tasks/motion_anomaly/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view THRESHOLD_FIELD_NAME = "threshold";
}

nlohmann::json MotionAnomalySettingsSerializer::to_json(const MotionAnomalySettings &item) const {
  auto json = nlohmann::json::object();
  json[THRESHOLD_FIELD_NAME] = item.threshold;
  return json;
};

MotionAnomalySettings MotionAnomalySettingsSerializer::from_json(const nlohmann::json &json_object) const {
  MotionAnomalySettings settings;
  settings.threshold = json_object.at(THRESHOLD_FIELD_NAME);
  return settings;
};
}