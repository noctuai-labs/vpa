#include "nct_bed_exit/bed_exit_workload.hpp"
#include <nct_core/batch.hpp>
#include <nct_core/utils/map.hpp>
#include <nct_core/log.hpp>

#include <fmt/format.h>

namespace nct::ml {

using frames::IBatchedFrames;

constexpr std::string_view LOG_TAG = "BedExitWorkload";
constexpr std::string_view PERF_TAG = "BedExitWorkload";

BedExitWorkload::BedExitWorkload(const std::string &name, const CUDAParameters &cuda_params)
    : AWorkload(name), cuda_parameters_(cuda_params) {}

void BedExitWorkload::initialize() {}

void BedExitWorkload::set_analytic_settings(const settings::BedExitModule &new_settings) {
  analytic_settings = new_settings;
}

std::optional<meta::BatchMeta> BedExitWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  Log::debug(LOG_TAG, fmt::format("Running Bed Exit workload"));

  const auto &stored_meta = batch_buffer.read_meta();
  auto bed_exit_meta = stored_meta.create_empty_matching();

  for (const auto &stored_frame_meta : stored_meta) {
    const auto &stream_id = stored_frame_meta.first;

    if (!analytic_settings.is_stream_enabled(stream_id)) {
      continue;
    }
    auto stream_settings = analytic_settings.at(stream_id);
    bed_exit_meta[stream_id].telemetry.bed_exit = BedExitTelemetryItem{{}, stream_settings};

    auto &bed_exit_properties = bed_exit_meta[stream_id].telemetry.bed_exit->value;
    const auto &detections = stored_frame_meta.second.telemetry.detector->value.objects;
    for (const auto &detection : detections) {
      const auto &confidence = detection.confidence;

      switch (detection.label) {
        case ObjectLabel::BED: {
          if (confidence >= stream_settings.bed_threshold) bed_exit_properties.beds.emplace_back(detection);
          break;
        }
        case ObjectLabel::PERSON: {
          if (confidence >= stream_settings.person_threshold) bed_exit_properties.people.emplace_back(detection);
          break;
        }
        case ObjectLabel::HUMAN_HEAD: {
          if (confidence >= stream_settings.head_threshold) bed_exit_properties.heads.emplace_back(detection);
          break;
        }
        default:
          break;
      }
    }
  }

  return bed_exit_meta;
}

}