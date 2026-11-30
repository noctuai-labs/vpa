//
// Created by mkuprowski on 04.08.22.
//

#include "nct_motion_anomaly_classifier/model_runner_factory.hpp"
#include "nct_motion_anomaly_classifier/motion_anomaly_detector.hpp"

using namespace nct::ml;

std::unique_ptr<IMotionAnomalyModelRunner> MotionAnomalyModelRunnerFactory::get(float anomaly_threshold) {
  return std::make_unique<motion_anomaly::MotionAnomalyDetector>(1, anomaly_threshold);
}