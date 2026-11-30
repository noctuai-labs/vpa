#include "nct_core/ml/tasks/pose_estimation/settings.hpp"

namespace nct::ml {
namespace {
constexpr std::string_view THRESHOLD_FIELD_NAME = "threshold";
}

nlohmann::json PoseEstimationSettingsSerializer::to_json(const PoseEstimationSettings &item) const {
  auto json = nlohmann::json();
  json[THRESHOLD_FIELD_NAME] = item.threshold;

  return json;
}

PoseEstimationSettings PoseEstimationSettingsSerializer::from_json(const nlohmann::json &json_object) const {
  PoseEstimationSettings settings;
  settings.threshold = json_object.at(THRESHOLD_FIELD_NAME);

  return settings;
}
}