#pragma once
#include "nct_core/ml/telemetry/telemetry_item.hpp"
#include "nct_core/ml/common/detection_status.hpp"
#include "nct_core/ml/tasks/detector.hpp"
#include "settings.hpp"

namespace nct::ml {

struct PPEItem {
  DetectionStatus status;
  float detection_confidence;

  PPEItem(DetectionStatus status, float detection_confidence)
      : status(status), detection_confidence(detection_confidence) {}

  bool operator==(const PPEItem &rhs) const {
    return status == rhs.status && detection_confidence == rhs.detection_confidence;
  }
  bool operator!=(const PPEItem &rhs) const { return !(rhs == *this); }
};

struct PPEPerson : public DetectedObject {
  PPEItem hard_hat;
  PPEItem vest;

  bool operator==(const PPEPerson &rhs) const {
    return static_cast<const DetectedObject &>(*this) == static_cast<const DetectedObject &>(rhs) &&
           std::tie(hard_hat, vest) == std::tie(rhs.hard_hat, rhs.vest);
  }

  bool operator!=(const PPEPerson &rhs) const { return !(rhs == *this); }
};

class PPETelemetry {
 public:
  std::vector<PPEPerson> people;

  bool operator==(const PPETelemetry &rhs) const { return people == rhs.people; }
  bool operator!=(const PPETelemetry &rhs) const { return !(rhs == *this); }
};

class PPEItemSerializer : public Serializer<PPEItem> {
 public:
  PPEItem from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const PPEItem &object) const override;

 private:
  DetectionStatusSerializer detection_status_serializer_;
};

class PPEPersonSerializer : public Serializer<PPEPerson> {
 public:
  PPEPerson from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const PPEPerson &object) const override;

 private:
  DetectedObjectSerializer detected_object_serializer_;
  PPEItemSerializer ppe_item_serializer_;
};

class PPETelemetryValueSerializer : public Serializer<PPETelemetry> {
 public:
  PPETelemetry from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const PPETelemetry &object) const override;

 private:
  PPEPersonSerializer ppe_person_seializer_;
};

using PPETelemetryItem = TelemetryItem<PPETelemetry, PPESettings>;
using PPETelemetryItemSerializer =
    TelemetryItemSerializer<PPETelemetryItem, PPETelemetryValueSerializer, PPESettingsSerializer>;

}