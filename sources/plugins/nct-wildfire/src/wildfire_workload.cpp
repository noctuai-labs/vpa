#include "nct_wildfire/wildfire_workload.hpp"
#include <nct_firesmoke_classifers/model_factories.hpp>
#include <nct_opencv/frames/transformers/extractor.hpp>

#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <fmt/ostream.h>
#include <nct_administration/context.hpp>
#include <nct_core/utils/env.hpp>
#include <ostream>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "WildfireWorkload";
constexpr std::string_view PERF_TAG = "Wildfire";
constexpr std::string_view PERF_TAG_2ND_STEP = "SecondStepWildfire";
}

namespace {
constexpr std::string_view CHECKPOINT_FIRST_INFERENCE = "FirstInferenceStep";
constexpr std::string_view CHECKPOINT_SECOND_INFERENCE = "SecondInferenceStep";
}

struct GridInsetDesc {
  UUID stream_id;
  int32_t row;
  int32_t col;
  RelativeBox bbox;
  datetime::Timestamp timestamp;
};

const datetime::Milliseconds SMOOTHING_TIME(EnvProvider::get("VPA_WILDFIRE_SMOOTHING_TIME_MS", 2000));

class WildfireGridResultBuilder {
 public:
  void set_score(float score, const GridIdx &grid_idx, DetectionStatus status, const RelativeBox &box) {
    if (score > max_confidence) {
      max_confidence = score;
    }

    cells.push_back(WildfireCellResult{grid_idx, score, status, box});

    if (status == DetectionStatus::DETECTED) {
      if (!suspected_box) {
        suspected_box = box;
      } else {
        float x1, x2, y1, y2;

        x1 = std::min(box.x1, suspected_box->x1);
        x2 = std::max(box.x2, suspected_box->x2);
        y1 = std::min(box.y1, suspected_box->y1);
        y2 = std::max(box.y2, suspected_box->y2);

        suspected_box = RelativeBox(x1, y1, x2, y2);
      }
    }
  }

  WildfireGridResult build(const FireSmokeSettings &settings) const {
    return WildfireGridResult{max_confidence,
                              ScoreInterpreter::evaluate_presence_positive(max_confidence, settings.smoke_threshold),
                              suspected_box, cells};
  }

  friend std::ostream &operator<<(std::ostream &os, const WildfireGridResultBuilder &result) {
    std::for_each(result.cells.begin(), result.cells.end(),
                  [&os](const WildfireCellResult &item) { os << item << ",\n"; });

    os << "max_confidence: " << result.max_confidence << ", suspected_box: [";
    if (result.suspected_box) {
      os << *result.suspected_box;
    }
    os << "]";
    return os;
  }

 private:
  float max_confidence{0.f};
  std::optional<RelativeBox> suspected_box;
  std::vector<WildfireCellResult> cells;
};

WildfireWorkload::WildfireWorkload(const std::string &name, CUDAParameters &cuda_params,
                                   const StaticWildfireSettings &internal_settings)
    : AWorkload(name), cuda_params(cuda_params), settings_(internal_settings) {}

void WildfireWorkload::initialize() {
  using namespace firesmoke;

  firesmoke_classifier_model_runner = ClassifierFactory::create(cuda_params, Variant::Wildfire);

  extractor_ = std::make_unique<frames::opencv::Extractor>();
}

std::optional<meta::BatchMeta> WildfireWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  auto timings = perf::Timings();
  auto probe = perf::ReportProbe(timings);

  auto stored_meta = batch_buffer.read_meta();
  auto fire_smoke_meta = stored_meta.create_empty_matching();
  auto all_frames = batch_buffer.get_frames();
  auto filtered_frames = all_frames->filter(analytic_settings_.get_enabled_streams());
  const auto num_streams = filtered_frames->get_frame_count();
  probe.report(perf::CHECKPOINT_READING_FRAMES);

  std::vector<nct::frames::BoxesToExtract> boxes_to_extract(num_streams);
  std::vector<GridInsetDesc> grid_insets_descriptions;

  for (auto index = 0; index < num_streams; index++) {
    const auto &frame = (*filtered_frames)[index];
    const auto &settings = analytic_settings_.at(frame.source_stream_uuid);

    const auto frame_res = frame.get_resolution();
    const auto &grid_res = settings_.grid_resolution;
    const auto x_step = 1.0f / grid_res.width;
    const auto y_step = 1.0f / grid_res.height;

    for (auto row = 0; row < grid_res.height; row++) {
      for (auto col = 0; col < grid_res.width; col++) {
        RelativeBox single_roi{std::max(col * x_step, 0.f), std::max(row * y_step, 0.f),
                               std::min((col + 1) * x_step, 1.0f), std::min((row + 1) * y_step, 1.0f)};

        boxes_to_extract[index].push_back(single_roi * frame_res);
        grid_insets_descriptions.push_back(
            GridInsetDesc{frame.source_stream_uuid, row, col, single_roi, frame.timestamp});
      }
    }
  }

  auto insets = extractor_->extract_regions(*filtered_frames, boxes_to_extract);
  auto batch_size = insets->get_frame_count();

  probe.report(perf::CHECKPOINT_PREPROCESS);
  std::vector<FiresmokeScore> results(batch_size);
  firesmoke_classifier_model_runner->classify(*insets, results);

  probe.report(CHECKPOINT_FIRST_INFERENCE);

  std::map<UUID, WildfireGridResultBuilder> grid_results;
  for (auto i = 0; i < batch_size; i++) {
    const auto &description = grid_insets_descriptions[i];
    const auto &raw_score = results[i];
    const auto &settings = analytic_settings_.at(description.stream_id);

    Log::debug(LOG_TAG, fmt::format("Inset: {}, row: {}, col: {}, idx: {} score: {}", description.stream_id,
                                    description.row, description.col, i, raw_score));
    if (!filters.contains(description.stream_id)) {
      filters.insert(std::make_pair(description.stream_id, GridFilters()));
    }
    auto &grid_filters = filters.at(description.stream_id);
    auto grid_idx = GridIdx{description.row, description.col};

    if (!grid_filters.contains(grid_idx)) {
      grid_filters.insert(std::make_pair(
          grid_idx, MaxChangeRateFilter(settings_.smoke_filter_settings, raw_score.smoke, description.timestamp)));
    }
    auto &cell_filter = grid_filters.at(grid_idx);
    cell_filter.add_sample(raw_score.smoke, description.timestamp);

    grid_results[description.stream_id].set_score(
        cell_filter.get_value(), grid_idx,
        ScoreInterpreter::evaluate_presence_positive(cell_filter.get_value(), settings.smoke_threshold),
        description.bbox);
  }

  std::for_each(grid_results.begin(), grid_results.end(), [&fire_smoke_meta, &filtered_frames, this](const auto &pair) {
    auto &frame = (*filtered_frames)[pair.first];

    auto wildfire_result = pair.second.build(analytic_settings_.at(pair.first));
    auto wildfire_result2nd = run_second_inference_step_if_needed(wildfire_result, frame);

    fire_smoke_meta[pair.first].telemetry.wildfire =
        WildfireTelemetryItem{wildfire_result2nd, analytic_settings_.at(pair.first)};

    // Filling the fire_smoke just to trick backend we're running firesmoke.
    fire_smoke_meta[pair.first].telemetry.fire_smoke =
        FireSmokeTelemetryItem{FireSmokeTelemetry{DetectionStatus::NOT_DETECTED, 0.f, wildfire_result2nd.smoke_status,
                                                  wildfire_result2nd.max_confidence, wildfire_result2nd.suspected_box}};
  });

  probe.report_total();

  return std::optional<meta::BatchMeta>(fire_smoke_meta);
}

void WildfireWorkload::on_stream_added(StreamID stream_id) {
  AWorkload::on_stream_added(stream_id);

  const auto &adm_ctx = adm::Context::get_instance();
  auto stream_uuid = adm_ctx.stream_id_resolver.get(stream_id);

  filters.emplace(std::make_pair(stream_uuid, GridFilters()));
}

void WildfireWorkload::set_analytic_settings(const settings::FireSmokeModule &new_settings) {
  analytic_settings_ = new_settings;
}

WildfireGridResult WildfireWorkload::run_second_inference_step_if_needed(const WildfireGridResult &grid_result,
                                                                         const frames::AFrame &frame) const {
  auto max_cell =
      std::max_element(grid_result.cells.begin(), grid_result.cells.end(),
                       [](const auto &c1, const auto &c2) { return c2.smoke_confidence > c1.smoke_confidence; });

  if (max_cell->smoke_confidence < settings_.first_step_threshold) {
    return WildfireGridResult{grid_result.max_confidence, grid_result.smoke_status, std::nullopt, grid_result.cells};
  }

  const auto x1_idx = std::max(0, max_cell->cell_idx.col - 1);
  const auto y1_idx = std::max(0, max_cell->cell_idx.row - 1);
  const auto x2_idx = std::min(settings_.grid_resolution.width, max_cell->cell_idx.col + 2);
  const auto y2_idx = std::min(settings_.grid_resolution.height, max_cell->cell_idx.row + 2);

  const auto x_step = 1.0f / settings_.grid_resolution.width;
  const auto y_step = 1.0f / settings_.grid_resolution.height;

  auto suspected_roi = RelativeBox(x1_idx * x_step, y1_idx * y_step, x2_idx * x_step, y2_idx * y_step);

  auto insets = extractor_->extract_regions(frame, {suspected_roi * frame.get_resolution()});

  std::vector<FiresmokeScore> second_run_scores(insets->get_frame_count());
  firesmoke_classifier_model_runner->classify(*insets, second_run_scores);

  auto score = second_run_scores[0];
  auto &settings = analytic_settings_.at(frame.source_stream_uuid);

  if (score.smoke > settings.smoke_threshold) {
    return WildfireGridResult{score.smoke, DetectionStatus::DETECTED, suspected_roi, grid_result.cells};
  } else {
    return WildfireGridResult{score.smoke, DetectionStatus::NOT_DETECTED, std::nullopt, grid_result.cells};
  }
}

}