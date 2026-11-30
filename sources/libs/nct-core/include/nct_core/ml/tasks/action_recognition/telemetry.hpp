#pragma once
#include "settings.hpp"
#include "nct_core/ml/common/detected_object.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"

namespace nct::ml {

enum class Action { STANDING, WALKING, RUNNING, FALLING, FIGHTING, UNKNOWN };

struct ActionRecognitionObject : public DetectedObject {
  Action action;
  float action_score;
};

using ActionRecognitionTelemetry = std::vector<ActionRecognitionObject>;

class ActionRecognitionTelemetrySerializer : public Serializer<ActionRecognitionTelemetry> {
 public:
  ActionRecognitionTelemetry from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const ActionRecognitionTelemetry& object) const override;
};

using ActionRecognitionTelemetryItem = TelemetryItem<ActionRecognitionTelemetry, ActionSettings>;
using ActionRecognitionTelemetryItemSerializer =
    TelemetryItemSerializer<ActionRecognitionTelemetry, ActionRecognitionTelemetrySerializer,
                            ActionClassificationSettingsSerializer>;
}