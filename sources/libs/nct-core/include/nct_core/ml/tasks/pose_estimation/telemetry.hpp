#pragma once

#include "settings.hpp"
#include "nct_core/ml/telemetry/telemetry_item.hpp"
#include "nct_core/ml/common/detected_object.hpp"

namespace nct::ml {

struct SkeletonPoint {
  AbsolutePoint coords = Point<int>(0, 0);
  float score = 0.0f;

  bool operator==(const SkeletonPoint &rhs) const {
    return std::tie(coords, score) == std::tie(rhs.coords, rhs.score);
  };
  bool operator!=(const SkeletonPoint &rhs) const { return !(*this == rhs); };
};

class Skeleton {
 public:
  static constexpr size_t length = 18;
  typedef std::array<SkeletonPoint, length> SkeletonPoints;

  Skeleton() = default;
  explicit Skeleton(SkeletonPoints &&points_arr);

  SkeletonPoints points;
  int num_valid_points{0};
  float score_sum{0.0f};
  float score{0.0f};
  std::optional<AbsoluteBox> bbox;

  AbsolutePoint get_center_point() const;
  void apply_point_transformation(const std::function<AbsolutePoint(AbsolutePoint)> &transformation);

  auto begin() { return points.begin(); }
  auto begin() const { return points.begin(); }
  auto end() { return points.end(); }
  auto end() const { return points.end(); }

  bool operator==(const Skeleton &rhs) const {
    return std::tie(points, num_valid_points, score_sum, score) ==
           std::tie(rhs.points, rhs.num_valid_points, rhs.score_sum, rhs.score);
  }

  bool operator!=(const Skeleton &rhs) const { return !(rhs == *this); }
};

struct PoseEstimationObject : public DetectedObject {
  Skeleton skeleton;
};

using PoseEstimationTelemetry = std::vector<PoseEstimationObject>;

class PoseEstimationTelemetrySerializer : public Serializer<PoseEstimationTelemetry> {
 public:
  PoseEstimationTelemetry from_json(const nlohmann::json &json) const;
  nlohmann::json to_json(const PoseEstimationTelemetry &object) const;
};

using PoseEstimationTelemetryItem = TelemetryItem<PoseEstimationTelemetry, PoseEstimationSettings>;
using PoseEstimationTelemetryItemSerializer =
    TelemetryItemSerializer<PoseEstimationTelemetry, PoseEstimationTelemetrySerializer,
                            PoseEstimationSettingsSerializer>;

}