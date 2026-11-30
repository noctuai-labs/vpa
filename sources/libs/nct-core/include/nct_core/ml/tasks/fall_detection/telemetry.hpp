#pragma once
#include "settings.hpp"
#include "nct_core/serialization.hpp"
#include "nct_core/ml/common/detected_object.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"

namespace nct::ml {

enum class PostureStatus { NOT_FALLEN, FALLEN };

class PostureStatusSerializer : public Serializer<PostureStatus> {
 public:
  PostureStatus from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const PostureStatus &object) const override;
};

struct FallDetectionPerson : public DetectedObject {
  PostureStatus posture_status{PostureStatus::NOT_FALLEN};
  float fall_confidence;

  bool operator==(const FallDetectionPerson &rhs) const {
    return static_cast<const DetectedObject &>(*this) == static_cast<const DetectedObject &>(rhs) &&
           std::tie(posture_status, fall_confidence) == std::tie(rhs.posture_status, rhs.fall_confidence);
  }

  bool operator!=(const FallDetectionPerson &rhs) const { return !(rhs == *this); }
};

class FallDetectionTelemetry {
 public:
  std::vector<FallDetectionPerson> people;

  bool operator==(const FallDetectionTelemetry &rhs) const { return people == rhs.people; }
  bool operator!=(const FallDetectionTelemetry &rhs) const { return !(rhs == *this); }
};

class FallDetectionPersonSerializer : public Serializer<FallDetectionPerson> {
 public:
  FallDetectionPerson from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const FallDetectionPerson &object) const override;

 private:
  DetectedObjectSerializer detected_object_serializer_;
  PostureStatusSerializer posture_status_serializer_;
};

class FallDetectionTelemetryValueSerializer : public Serializer<FallDetectionTelemetry> {
 public:
  FallDetectionTelemetry from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const FallDetectionTelemetry &object) const override;

 private:
  FallDetectionPersonSerializer fall_detection_person_serializer_;
};

using FallDetectionTelemetryItem = TelemetryItem<FallDetectionTelemetry, FallDetectionSettings>;
using FallDetectionTelemetryItemSerializer =
    TelemetryItemSerializer<FallDetectionTelemetryItem, FallDetectionTelemetryValueSerializer,
                            FallDetectionSettingsSerializer>;

}