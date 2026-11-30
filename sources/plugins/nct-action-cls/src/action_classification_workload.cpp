#include "nct_action_classification/action_classification_workload.hpp"
#include <nct_action_classifiers/model_factory.hpp>
#include <nct_core/log.hpp>

namespace nct::ml {

constexpr std::string_view LOG_TAG = "ActionClassification";

struct SequencesAssignment {
  std::vector<ObjectID> object_ids;
  std::vector<StreamID> stream_ids;
  SequenceReferences sequences;
  std::vector<ml::meta::Detection> detections;

  void add(const StreamID stream_id, const ObjectID object_id, const SkeletonSequence &sequence,
           const meta::Detection &detection) {
    object_ids.push_back(object_id);
    stream_ids.push_back(stream_id);
    sequences.push_back(std::ref(sequence));
    detections.emplace_back(detection);
  }
};

ActionClassificationWorkload::ActionClassificationWorkload(const std::string &name, CUDAParameters &cuda_params)
    : AWorkload(name),
      sequence_cache(ml::SequenceCache(datetime::Seconds(10))),
      filter_block(ml::har::ActionScoreFilterBlock(datetime::Seconds(10))),
      cuda_params_(cuda_params) {}

void ActionClassificationWorkload::initialize() {
  Log::debug(LOG_TAG, "Initializing plugin");
  model_runner = ml::har::ModelFactory::create(cuda_params_);
}

std::optional<meta::BatchMeta> ActionClassificationWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  Log::debug(LOG_TAG, "Running action classification workload");
  const auto &stored_meta = batch_buffer.read_meta();
  auto action_meta = stored_meta.create_empty_matching();

  auto timestamp = datetime::now();
  sequence_cache.clear_stale(timestamp);
  filter_block.clear_stale(timestamp);

  SequencesAssignment assignment;

  for (const auto &[stream_key, frame_metadata] : stored_meta) {
    if (!analytic_settings_.enabled_streams.contains(stream_key.uuid)) {
      continue;
    }

    for (const auto &detection : frame_metadata.detections) {
      auto skeleton = detection.properties.skeleton;
      if (!skeleton) {
        continue;
      }

      sequence_cache.update(detection.id, *skeleton, timestamp);
      assignment.add(stream_key.id, detection.id, sequence_cache.at(detection.id), detection);
    }
  }

  if (assignment.sequences.empty()) {
    return action_meta;
  }

  const auto action_scores = model_runner->run(assignment.sequences);

  for (auto i = 0; i < action_scores.size(); i++) {
    const auto &stream_id = assignment.stream_ids[i];
    const auto &object_id = assignment.object_ids[i];
    auto &detection = assignment.detections[i];
    const auto &scores = action_scores[i];
    filter_block.update(object_id, scores, timestamp);

    ml::meta::DetectionProperties detection_properties;
    detection_properties.action = filter_block.at(detection.id);

    action_meta[stream_id].detections.add(meta::Detection(detection, detection_properties));
  }

  return std::optional<meta::BatchMeta>(action_meta);
}

}