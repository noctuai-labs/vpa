//
// Created by mkuprowski on 07.09.22.
//
#include <cmath>
#include "../include/nct_motion_anomaly_classifier/standard_scaler.hpp"
using namespace nct::ml::motion_anomaly;

void StandardScaler::scale_observation(Observation &observation_to_scale) {
  const auto& velocity_scale = scaler_values.at(0);
  const auto& direction_scale = scaler_values.at(1);
  const auto& size_scale = scaler_values.at(2);
  observation_to_scale.velocity_ = (observation_to_scale.velocity_ - velocity_scale.mean_) / std::sqrt(velocity_scale.variance_);
  observation_to_scale.direction_ = (observation_to_scale.direction_ - direction_scale.mean_) / std::sqrt(direction_scale.variance_);
  observation_to_scale.size_ = (observation_to_scale.size_ - size_scale.mean_) / std::sqrt(size_scale.variance_);
}
