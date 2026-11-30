#include "nct_falldetection_cls/falldetection_workload.hpp"
#include "nct_plugin_common/tools/square_box_transformer.hpp"
#include "nct_plugin_common/tools/zone_interpreter.hpp"

#include <nct_communication/broker.hpp>
#include <nct_fall_classifiers/fall_model_factories.hpp>
#include <nct_core/log.hpp>
#include <nct_core/utils/map.hpp>
#include <nct_core/utils/env.hpp>

#include <fmt/format.h>

namespace nct::ml {

using frames::IBatchedFrames;

namespace {
constexpr std::string_view LOG_TAG = "FallDetectionClsWorkload";
constexpr std::string_view PERF_TAG = "fallClsWorkload";
constexpr std::string_view OBSERVABILITY_TAG = "FalldetectionCLS";
const auto SMOOTHING_TIMEOUT = datetime::Seconds(600);
}

FallDetectionWorkload::FallDetectionWorkload(const std::string &name, const CUDAParameters &cuda_params)
    : AWorkload(name), cuda_parameters_(cuda_params), smoothing_block(SMOOTHING_TIMEOUT) {
  filter_function_ = [this](const DetectedObject &detection, const frames::AFrame &src_frame) -> bool {
    if (!analytic_settings_.is_stream_enabled(src_frame.source_stream_uuid)) {
      return false;
    }

    const auto &current_settings = analytic_settings_.at(src_frame.source_stream_uuid);
    const auto &detection_threshold = current_settings.detector_threshold;

    if (detection.label != ObjectLabel::PERSON) return false;

    if (detection.confidence < detection_threshold) return false;

    if (current_settings.inclusion_areas.has_value()) {
      const auto &inclusion_polygons = current_settings.inclusion_areas.value();
      if (!detection_in_zone(detection.relative_box, inclusion_polygons)) return false;
    }

    if (current_settings.excluded_areas.has_value()) {
      const auto &exclusion_polygons = current_settings.excluded_areas.value();
      if (detection_in_zone(detection.relative_box, exclusion_polygons)) {
        return false;
      }
    }

    return true;
  };
  inset_extractor_ = std::make_unique<InsetExtractor>(filter_function_, to_square_box);
}

void FallDetectionWorkload::initialize() {
  auto model_variant = EnvProvider::get("VPA_FALL_CLASSIFIER_MODEL_VARIANT", "Default");

  model_runner = fall_detection::FallClassifierModelRunnerFactory::create(cuda_parameters_, model_variant);
}

void FallDetectionWorkload::set_analytic_settings(const settings::FallDetectionModule &new_settings) {
  analytic_settings_ = new_settings;
}

std::optional<meta::BatchMeta> FallDetectionWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  Log::debug(LOG_TAG, fmt::format("Runnning FallDetection Workload"));
  auto timings = perf::Timings();
  auto probe = perf::ReportProbe(timings);

  const auto &stored_meta = batch_buffer.read_meta();
  auto fall_meta = stored_meta.create_empty_matching();
  smoothing_block.clear_stale(datetime::now());
  auto insets = inset_extractor_->create_insets(batch_buffer);
  probe.report(perf::CHECKPOINT_READING_FRAMES_AND_PREPROCESS);
  const auto insets_stats = insets.get_num_frames_per_stream();
  const auto batch_size = insets.size();

  for (const auto &stored_frame_meta : stored_meta) {
    const auto &stream_id = stored_frame_meta.first;
    if (analytic_settings_.is_stream_enabled(stream_id)) {
      fall_meta[stream_id].telemetry.fall_detection = FallDetectionTelemetryItem{{}, analytic_settings_.at(stream_id)};
      const uint32_t obj_of_interest_count = (insets_stats.contains(stream_id)) ? insets_stats.at(stream_id) : 0;
      num_objects_of_interests_counter_.set_count(stream_id, obj_of_interest_count);
    } else {
      num_objects_of_interests_counter_.set_count(stream_id, 0);
    }
  }

  auto model_scores = model_runner->classify(*insets.frames);
  probe.report(perf::CHECKPOINT_INFERENCE);

  for (auto i = 0; i < batch_size; i++) {
    auto &detection = insets.detections[i].second;
    auto &stream_uuid = insets.detections[i].first;
    auto raw_score = model_scores[i];

    auto final_score = get_final_fall_score(detection.id, datetime::now(), raw_score);

    auto &settings = analytic_settings_.at(stream_uuid);
    auto status = score_interpreter_.interpret(final_score, settings.fall_threshold);

    fall_meta[stream_uuid].telemetry.fall_detection->value.people.push_back(
        FallDetectionPerson{detection, status, final_score});
  }
  probe.report(perf::CHECKPOINT_POSTPROCESS);
  probe.report_total();

  communication::AnalyticStepTime::publish_all(std::string{OBSERVABILITY_TAG}, timings);
  communication::publish_observability_message<communication::AnalyticBatchSize>(std::string{OBSERVABILITY_TAG},
                                                                                 batch_size);
  communication::publish_observability_message<communication::AnalyticNumObjectsOfInterests>(
      std::string{OBSERVABILITY_TAG}, num_objects_of_interests_counter_.count_total());

  performance_report_ = perf::Report(batch_size, PERF_TAG, std::move(timings));
  (*performance_report_) += model_runner->get_last_performance_report();

  return std::optional<meta::BatchMeta>(fall_meta);
}

FallScore FallDetectionWorkload::get_final_fall_score(ObjectID object_id, const datetime::Timestamp &timestamp,
                                                      const FallScore &raw_score) {
  if (use_tracker_) {
    smoothing_block.update(object_id, raw_score, timestamp);
    auto smoothed_score = smoothing_block.at(object_id);
    return smoothed_score;
  } else {
    return raw_score;
  }
}

}
