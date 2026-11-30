#include "nct_firesmoke/firesmoke_workload.hpp"

#include <nct_administration/context.hpp>
#include <nct_communication/broker.hpp>
#include <nct_core/log.hpp>
#include <nct_firesmoke_classifers/model_factories.hpp>
#include <nct_opencv/frames/transformers/extractor.hpp>

#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "FiresmokeWorkload";
constexpr std::string_view PERF_TAG = "FireSmoke";
constexpr std::string_view PERF_TAG_2ND_STEP = "SecondStepFireSmoke";
}

namespace {
constexpr std::string_view CHECKPOINT_FIRST_INFERENCE = "FirstInferenceStep";
constexpr std::string_view CHECKPOINT_SECOND_INFERENCE = "SecondInferenceStep";
}

FiresmokeWorkload::FiresmokeWorkload(const std::string &name, CUDAParameters &cuda_params,
                                     const StaticWildfireSettings &internal_settings)
    : AWorkload(name), cuda_params(cuda_params), settings_(internal_settings) {}

void FiresmokeWorkload::initialize() {
  using namespace firesmoke;

  firesmoke_cams_model_runner = CAMClassifierFactory::create(cuda_params, settings_.model_variant);
  firesmoke_classifier_model_runner = ClassifierFactory::create(cuda_params, settings_.model_variant);

  extractor_ = std::make_unique<frames::opencv::Extractor>();
}

std::optional<meta::BatchMeta> FiresmokeWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  perf::Timings timings;
  perf::ReportProbe probe(timings);

  auto stored_meta = batch_buffer.read_meta();
  auto fire_smoke_meta = stored_meta.create_empty_matching();
  auto all_frames = batch_buffer.get_frames();
  auto filtered_frames = all_frames->filter(analytic_settings_.get_enabled_streams());
  const auto batch_size = filtered_frames->get_frame_count();
  probe.report(perf::CHECKPOINT_READING_FRAMES);

  std::vector<nct::frames::BoxesToExtract> boxes_to_extract(batch_size);
  for (auto index = 0; index < batch_size; index++) {
    const auto &frame = (*filtered_frames)[index];
    const auto &settings = analytic_settings_.at(frame.source_stream_uuid);
    const auto &roi = settings.roi_rect;

    boxes_to_extract[index].push_back(roi * frame.get_resolution());
  }

  auto insets = extractor_->extract_regions(*filtered_frames, boxes_to_extract);

  probe.report(perf::CHECKPOINT_PREPROCESS);
  auto results = firesmoke_cams_model_runner->classify(*insets);
  probe.report(CHECKPOINT_FIRST_INFERENCE);

  std::optional<perf::Report> second_look_perf_report;
  if (settings_.is_second_step_enabled) {
    second_look_perf_report = run_second_look(*insets, results);
    probe.report(CHECKPOINT_SECOND_INFERENCE);
  }

  for (auto i = 0; i < batch_size; i++) {
    const auto &frame = (*insets)[i];
    const auto &stream_uuid = frame.source_stream_uuid;
    const auto &settings = analytic_settings_.at(stream_uuid);
    const auto &raw_score = results[i];

    auto &filter = filters[stream_uuid];
    const auto stored_score = filter.get();
    filter.update(FiresmokeScore{raw_score.fire, raw_score.smoke}, frame.timestamp);
    const auto filtered_score = filter.get();

    Log::debug(LOG_TAG, fmt::format("[stream: {}] stored: {}, filtered: {} raw: {}", stream_uuid, stored_score,
                                    filtered_score, raw_score));

    const auto result =
        interpreter.interpret(FiresmokeScore{filtered_score.fire, filtered_score.smoke, raw_score.suspected_box},
                              settings, frame.get_resolution());

    fire_smoke_meta[stream_uuid].telemetry.fire_smoke = FireSmokeTelemetryItem{result, settings};
  }
  probe.report(perf::CHECKPOINT_POSTPROCESS);
  probe.report_total();

  communication::AnalyticStepTime::publish_all(std::string{PERF_TAG}, timings);
  communication::publish_observability_message<communication::AnalyticBatchSize>(std::string{PERF_TAG}, batch_size);
  communication::publish_observability_message<communication::AnalyticNumObjectsOfInterests>(
      std::string{PERF_TAG}, analytic_settings_.get_num_of_enabled_streams());

  performance_report = perf::Report(batch_buffer.get_batch_size(), PERF_TAG, std::move(timings));
  (*performance_report) += firesmoke_cams_model_runner->get_last_performance_report();
  (*performance_report) += firesmoke_classifier_model_runner->get_last_performance_report();
  (*performance_report) += second_look_perf_report;

  return std::optional<meta::BatchMeta>(fire_smoke_meta);
}

void FiresmokeWorkload::on_stream_added(StreamID stream_id) {
  AWorkload::on_stream_added(stream_id);

  const auto &adm_ctx = adm::Context::get_instance();
  auto stream_uuid = adm_ctx.stream_id_resolver.get(stream_id);

  filters.emplace(
      std::make_pair(stream_uuid, FiresmokeFilter(settings_.fire_filter_settings, settings_.smoke_filter_settings)));
}

void FiresmokeWorkload::set_analytic_settings(const settings::FireSmokeModule &new_settings) {
  analytic_settings_ = new_settings;
}

perf::Report FiresmokeWorkload::run_second_look(frames::IBatchedFrames &batched_frames,
                                                std::vector<FiresmokeScore> &first_look_outputs) {
  auto timings = perf::Timings();
  auto probe = perf::ReportProbe(timings);

  int batch_size = batched_frames.get_frame_count();
  auto boxes_to_extract = std::vector<nct::frames::BoxesToExtract>(batch_size);
  std::vector<uint8_t> first_look_indices;

  for (int batch_idx = 0; batch_idx < batch_size; batch_idx++) {
    auto result = first_look_outputs[batch_idx];

    if (result.suspected_box.has_value()) {
      if (result.suspected_box.value().area > settings_.min_close_look_size) {
        boxes_to_extract[batch_idx].push_back(result.suspected_box.value());
        first_look_indices.push_back(batch_idx);
      }
    }
  }

  auto insets = extractor_->extract_regions(batched_frames, boxes_to_extract);
  if (insets->get_frame_count() == 0) {
    return perf::Report(batch_size, PERF_TAG_2ND_STEP, std::move(timings));
  }

  probe.report(perf::CHECKPOINT_PREPROCESS);
  // IMPORTANT NOTICE: All of this and below will break if we change the assumption that there is only one fire box for
  // second look per frame
  std::vector<FiresmokeScore> second_look_scores(insets->get_frame_count());
  firesmoke_classifier_model_runner->classify(*insets, second_look_scores);
  probe.report(perf::CHECKPOINT_INFERENCE);

  for (auto index = 0; index < second_look_scores.size(); index++) {
    auto &score = first_look_outputs[first_look_indices.at(index)];
    const auto &second_look_score = second_look_scores[index];
    score.fire = second_look_score.fire;
    score.smoke = second_look_score.smoke;
  }

  probe.report(perf::CHECKPOINT_POSTPROCESS);

  return perf::Report(batch_size, PERF_TAG_2ND_STEP, std::move(timings));
}

std::optional<perf::Report> FiresmokeWorkload::get_last_performance_report() const { return performance_report; }

}