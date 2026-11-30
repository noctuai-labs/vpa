#include "ppe_workload.hpp"
#include <nct_communication/broker.hpp>
#include <nct_ppe_classifiers/model_runner_factory.hpp>
#include <nct_plugin_common/tools/zone_interpreter.hpp>

#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "PPEWorkload";
constexpr std::string_view OBSERVABILITY_TAG = "PPE";
}

PPEWorkload::PPEWorkload(const std::string &name, CUDAParameters &cuda_parameters, StaticPPESettings internal_settings)
    : AWorkload(name), cuda_parameters(cuda_parameters), filters_state(internal_settings.filters_invalidation_timeout) {
  filter_function_ = [this](const DetectedObject &detection, const frames::AFrame &src_frame) -> bool {
    if (!analytic_settings_.is_stream_enabled(src_frame.source_stream_uuid)) {
      return false;
    }

    const auto &current_settings = analytic_settings_.at(src_frame.source_stream_uuid);
    const auto &detection_threshold = current_settings.person_detection_threshold;

    if (detection.label != ObjectLabel::PERSON) return false;

    if (detection.confidence < detection_threshold) return false;

    if (current_settings.inclusion_areas) {
      const auto &inclusion_polygons = current_settings.inclusion_areas.value();
      if (!detection_in_zone(detection.relative_box, inclusion_polygons)) return false;
    }

    if (current_settings.excluded_areas) {
      const auto &exclusion_polygons = current_settings.excluded_areas.value();
      if (detection_in_zone(detection.relative_box, exclusion_polygons)) {
        return false;
      }
    }

    return true;
  };

  inset_extractor_ = std::make_unique<InsetExtractor>(filter_function_);
}

void PPEWorkload::initialize() {
  hat_vest_classifier_model_runner = PPEClassifierModelFactory::create(cuda_parameters);
}

std::optional<meta::BatchMeta> PPEWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  auto timings = perf::Timings();
  auto probe = perf::ReportProbe(timings);

  const auto &stored_meta = batch_buffer.read_meta();
  auto ppe_meta = stored_meta.create_empty_matching();
  auto batched_frames = batch_buffer.get_frames();
  auto timestamp = datetime::now();
  filters_state.clear_stale(timestamp);
  const auto insets = inset_extractor_->create_insets(batch_buffer);
  probe.report(perf::CHECKPOINT_READING_FRAMES_AND_PREPROCESS);

  const auto insets_stats = insets.get_num_frames_per_stream();
  for (const auto &stored_frame_meta : stored_meta) {
    const auto &stream_id = stored_frame_meta.first;
    if (analytic_settings_.is_stream_enabled(stream_id)) {
      ppe_meta[stream_id].telemetry.ppe = PPETelemetryItem{{}, analytic_settings_.at(stream_id)};
      const uint32_t obj_of_interest_count = (insets_stats.contains(stream_id)) ? insets_stats.at(stream_id) : 0;
      num_objects_of_interests_counter_.set_count(stream_id, obj_of_interest_count);
    } else {
      num_objects_of_interests_counter_.set_count(stream_id, 0);
    }
  }

  auto batched_scores = hat_vest_classifier_model_runner->classify(*insets.frames);
  probe.report(perf::CHECKPOINT_INFERENCE);

  for (auto i = 0; i < insets.size(); i++) {
    auto &org_detection = insets.detections[i].second;
    auto &stream_uuid = insets.detections[i].first;

    auto settings = analytic_settings_.at(stream_uuid);
    auto raw_score = batched_scores[i];
    auto final_score = get_final_ppe_score(org_detection.id, timestamp, raw_score);
    auto result = interpreter.interpret(final_score, settings);

    Log::debug(LOG_TAG,
               fmt::format("PPE: stream: {} - person: {}, raw hat: {}, raw vest: {}", stream_uuid, org_detection,
                           raw_score.hat_equipped_probability, raw_score.vest_equipped_probability));

    PPEPerson ppe_person{org_detection, PPEItem{result.helmet_present, result.helmet_present_probability},
                         PPEItem{result.vest_present, result.vest_present_probability}};

    auto &people_collection = ppe_meta[stream_uuid].telemetry.ppe->value.people;
    people_collection.push_back(ppe_person);
  }
  probe.report(perf::CHECKPOINT_POSTPROCESS);
  probe.report_total();

  communication::AnalyticStepTime::publish_all(std::string{OBSERVABILITY_TAG}, timings);
  communication::publish_observability_message<communication::AnalyticBatchSize>(std::string{OBSERVABILITY_TAG},
                                                                                 insets.size());
  communication::publish_observability_message<communication::AnalyticNumObjectsOfInterests>(
      std::string{OBSERVABILITY_TAG}, num_objects_of_interests_counter_.count_total());

  return std::optional<meta::BatchMeta>(ppe_meta);
}

void PPEWorkload::set_analytic_settings(const settings::PPEModule &new_settings) {
  Log::debug(LOG_TAG, "Updating analytic setitngs");
  analytic_settings_ = new_settings;
}

PPEScore PPEWorkload::get_final_ppe_score(ObjectID object_id, const datetime::Timestamp &timestamp,
                                          const PPEScore raw_score) {
  if (use_tracker_) {
    filters_state.update(object_id, raw_score, timestamp);
    return filters_state.at(object_id);
  } else {
    return raw_score;
  }
}

}