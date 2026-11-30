#include "nct_core/ml/tasks/fire_smoke/settings.hpp"

namespace nct::ml {

namespace {
constexpr std::string_view FIRE_THRESHOLD_FIELD_NAME = "fireThreshold";
constexpr std::string_view SMOKE_THRESHOLD_FIELD_NAME = "smokeThreshold";
constexpr std::string_view ROI_RECTANGLE_FIELD_NAME = "roiRect";
}

nlohmann::json FireSmokeSettingsSerializer::to_json(const FireSmokeSettings &item) const {
  auto json = nlohmann::json();
  json[FIRE_THRESHOLD_FIELD_NAME] = item.fire_threshold;
  json[SMOKE_THRESHOLD_FIELD_NAME] = item.smoke_threshold;
  json[ROI_RECTANGLE_FIELD_NAME] = roi_rect_serializer_.to_json(item.roi_rect);

  return json;
}

FireSmokeSettings FireSmokeSettingsSerializer::from_json(const nlohmann::json &json_object) const {
  FireSmokeSettings settings;

  settings.fire_threshold = json_object.at(FIRE_THRESHOLD_FIELD_NAME);
  settings.smoke_threshold = json_object.at(SMOKE_THRESHOLD_FIELD_NAME);

  if (json_object.contains(ROI_RECTANGLE_FIELD_NAME) && !json_object.at(ROI_RECTANGLE_FIELD_NAME).is_null()) {
    settings.roi_rect = roi_rect_serializer_.from_json(json_object.at(ROI_RECTANGLE_FIELD_NAME));
  }

  return settings;
}

}