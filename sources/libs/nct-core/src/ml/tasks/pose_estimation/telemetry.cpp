#include "nct_core/ml/tasks/pose_estimation/telemetry.hpp"

namespace nct::ml {

Skeleton::Skeleton(std::array<SkeletonPoint, length> &&points_arr) : points(std::move(points_arr)) {
  struct Points {
    AbsolutePoint top_left;
    AbsolutePoint bottom_right;
  };

  std::optional<Points> roi;

  for (const auto &point : points) {
    if (point.score == 0.0f) continue;
    score_sum += point.score;

    auto &coords = point.coords;
    if (++num_valid_points == 1) {  // Encountered first valid point
      roi = Points{coords, coords};
    } else {
      if (coords.x < roi->top_left.x) roi->top_left.x = coords.x;
      if (coords.y < roi->top_left.y) roi->top_left.y = coords.y;
      if (coords.x > roi->bottom_right.x) roi->bottom_right.x = coords.x;
      if (coords.y > roi->bottom_right.y) roi->bottom_right.y = coords.y;
    }
  }

  if (num_valid_points >= 2) {
    bbox = AbsoluteBox(roi->top_left, roi->bottom_right);
  }

  score = score_sum / length;
}

AbsolutePoint Skeleton::get_center_point() const {
  if (bbox.has_value()) {
    return bbox->get_center_point();
  }

  if (num_valid_points == 0) {
    return AbsolutePoint(0, 0);
  }

  auto x_sum = 0;
  auto y_sum = 0;
  for (auto point : points) {
    x_sum += point.coords.x;
    y_sum += point.coords.y;
  }

  return AbsolutePoint(x_sum / num_valid_points, y_sum / num_valid_points);
}

void Skeleton::apply_point_transformation(const std::function<AbsolutePoint(AbsolutePoint)> &transformation) {
  for (auto i = 0; i < length; i++) {
    points[i].coords = transformation(points[i].coords);
  }
  if (bbox.has_value()) {
    bbox = AbsoluteBox(transformation(bbox->top_left), transformation(bbox->bottom_right));
  }
}

PoseEstimationTelemetry PoseEstimationTelemetrySerializer::from_json(const nlohmann::json &json) const {
  throw NotImplementedError("PoseEstimationTelemetry is not serializable");
}

nlohmann::json PoseEstimationTelemetrySerializer::to_json(const PoseEstimationTelemetry &object) const {
  throw NotImplementedError("PoseEstimationTelemetry is not serializable");
}
}