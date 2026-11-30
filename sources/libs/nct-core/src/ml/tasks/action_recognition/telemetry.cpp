#include "nct_core/ml/tasks/action_recognition/telemetry.hpp"

namespace nct::ml {

ActionRecognitionTelemetry ActionRecognitionTelemetrySerializer::from_json(const nlohmann::json& json) const {
  throw NotImplementedError("Action recogntion telemetry is not implemented");
}

nlohmann::json ActionRecognitionTelemetrySerializer::to_json(const ActionRecognitionTelemetry& object) const {
  throw NotImplementedError("Action recogntion telemetry is not implemented");
}
}