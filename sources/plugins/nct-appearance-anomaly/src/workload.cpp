#include "nct_appearance_anomaly/workload.hpp"
#include <nct_appearance_anomaly_classifier/model_runner_factory.hpp>

namespace nct {

AppearanceAnomalyWorkload::AppearanceAnomalyWorkload(
    const std::string &name,
    CUDAParameters &cuda_parameters,
    StaticAppearanceAnomalySettings internal_settings) :
    AWorkload(name),
    cuda_parameters(cuda_parameters),
    filters_state(internal_settings.filters_invalidation_timeout),
    interpreter(internal_settings.anomaly_threshold) {

  extractor = std::make_unique<InsetExtractor>([this](const ml::meta::Detection &detection,
                                                      const frames::AFrame &src_frame) -> bool {
    if (!analytic_settings.enabled_streams.contains(src_frame.source_stream_uuid)) {
      return false;
    }

    if (detection.object.label != ml::ObjectLabel::PERSON) {
      return false;
    }

    return true;
  });
}

void AppearanceAnomalyWorkload::initialize() {
  classifier_model_runner = ml::AppearanceAnomalyModelRunnerFactory::create(cuda_parameters);
}

void AppearanceAnomalyWorkload::set_analytic_settings(const settings::AppearanceAnomalyModule &new_settings) {
  analytic_settings = new_settings;
}

std::optional<ml::meta::BatchMeta> AppearanceAnomalyWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  const auto &stored_meta = batch_buffer.read_meta();
  auto appearance_anomaly_meta = stored_meta.create_empty_matching();
  auto batched_frames = batch_buffer.get_frames();

  auto timestamp = datetime::now();
  filters_state.clear_stale(timestamp);

  const auto insets = extractor->create_insets(batch_buffer);

  if (insets.detections.empty()) {
    return std::nullopt;
  }

  auto batched_scores = classifier_model_runner->classify(*insets.frames);

  for (auto i = 0; i < insets.size(); i++) {
    auto &detection = insets.detections[i].second;
    auto &stream_id = insets.detections[i].first;
    auto anomaly_score = batched_scores[i];
    filters_state.update(detection.id, anomaly_score, timestamp);
    auto &smoothed_score = filters_state.at(detection.id);

    auto result = interpreter.interpret(smoothed_score);

    ml::meta::DetectionProperties detection_properties;
    detection_properties.appearance_anomaly = ml::meta::AppearanceAnomaly(
        result.anomaly_detected,
        result.probability
    );

    appearance_anomaly_meta[stream_id].detections.add(
        ml::meta::Detection(detection, detection_properties)
    );
  }

  return std::optional<ml::meta::BatchMeta>(appearance_anomaly_meta);
}

}

