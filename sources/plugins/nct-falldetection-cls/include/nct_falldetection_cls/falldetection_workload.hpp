#pragma once

#include "score_interpreter.hpp"

#include "nct_core/plugin/workload.hpp"
#include "nct_core/geometry/primitives.hpp"
#include "nct_core/utils/gpu_parameters.hpp"
#include "nct_core/camera_info.hpp"

#include "nct_core/batch.hpp"
#include "nct_core/ml/tasks/fall_detection.hpp"

#include "nct_settings/analytics/model.hpp"
#include "nct_settings/analytics/falldetection.hpp"

#include <nct_plugin_common/inset_extractor.hpp>
#include <nct_plugin_common/observability/num_obj_of_interests_counter.hpp>

#include "smoothing.hpp"

namespace nct::ml {

class FallDetectionWorkload : public AWorkload {
 public:
  explicit FallDetectionWorkload(const std::string &name, const CUDAParameters &cuda_params);

  void set_analytic_settings(const settings::FallDetectionModule &new_settings);
  std::optional<perf::Report> get_last_performance_report() const override { return performance_report_; }

 private:
  settings::FallDetectionModule analytic_settings_;
  CUDAParameters cuda_parameters_;
  FallScoreInterpreter score_interpreter_;
  std::unique_ptr<InsetExtractor> inset_extractor_;
  FallScoreSmoothingBlock smoothing_block;
  DetectionFilterFn filter_function_;
  observability::NumObjectsOfInterestsCounter num_objects_of_interests_counter_;

  std::optional<meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) override;
  std::unique_ptr<AFallClassifier> model_runner;
  std::optional<perf::Report> performance_report_;
  FallScore get_final_fall_score(ObjectID object_id, const datetime::Timestamp &timestamp, const FallScore &raw_score);

  void initialize() override;
};
}