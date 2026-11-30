#include "pose_estimation_workload.hpp"
#include <utility>
#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <nct_pose_estimators/model_factory.hpp>
#include <nct_opencv/frames/transformers/mosaicer.hpp>

namespace nct {

constexpr std::string_view LOG_TAG = "PoseEstimationWorkload";

PoseEstimationWorkload::PoseEstimationWorkload(const std::string &name,
                                               CUDAParameters &cuda_parameters) :
    AWorkload(name) {
  inset_extractor_ = std::make_unique<InsetExtractor>([this](const ml::meta::Detection &detection,
                                                             const frames::AFrame &src_frame) -> bool {
    if (!analytic_settings_.enabled_streams.contains(src_frame.source_stream_uuid)) {
      return false;
    }

    if (detection.object.label != ml::ObjectLabel::PERSON) {
      return false;
    }

    return true;
  });
  model_runner_ = ml::pose::ModelFactory::create(cuda_parameters);
}

void PoseEstimationWorkload::initialize() {
  Log::debug(LOG_TAG, "Initializing workload");
  mosaicer_ = std::make_unique<frames::opencv::Mosaicer>(4, Resolution(448, 448), Resolution(2, 2),
                                                         std::make_unique<frames::opencv::MaintainAspectRatioResizer>(),
                                                         std::make_unique<frames::MosaicArranger>(4, 2, 2));
}

std::optional<ml::meta::BatchMeta> PoseEstimationWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  Log::debug(LOG_TAG, "Running PoseEstimation workload");

  const auto &stored_meta = batch_buffer.read_meta();
  auto pose_meta = stored_meta.create_empty_matching();
  auto insets = inset_extractor_->create_insets(batch_buffer);

  Log::debug(LOG_TAG, fmt::format("Insets length: {}", insets.size()));

  std::vector<ObjectID> inset_ids;

  if (insets.size() == 0) {
    return pose_meta;
  }

  std::transform(
      insets.detections.begin(),
      insets.detections.end(),
      std::back_inserter(inset_ids),
      [](DetectionFromStream &detection) {
        return detection.second.id;
      }
  );

  auto mosaic_result = mosaicer_->mosaic_batch(*insets.frames, inset_ids);

  auto batch_skeletons = model_runner_->estimate(mosaic_result.frames);

  auto mosaic_idx = 0;
  for (const auto &skeletons : batch_skeletons) {
    Log::info(LOG_TAG, fmt::format("Skeletons num: {}", skeletons.size()));
    for (const auto &skeleton : skeletons) {
      try {
        auto person_id = mosaicer_->get_object_id_from_point(mosaic_idx, skeleton.get_center_point());
        auto inset_source = std::find_if(insets.detections.begin(),
                                         insets.detections.end(),
                                         [person_id](const auto &item) {
                                           return item.second.id == person_id;
                                         });

        if (inset_source == insets.detections.end()) {
          Log::warn(LOG_TAG, "Could not match skeleton with detection");
          continue;
        }

        auto stream_id = inset_source->first;
        auto &inset_detection = inset_source->second;

        auto transformed_skeleton = skeleton;
        transformed_skeleton.apply_point_transformation([this, &person_id, &inset_detection](const AbsolutePoint &point) {
          return mosaicer_->translate_object_point(person_id, point) + inset_detection.object.bbox.top_left;
        });

        ml::meta::DetectionProperties detection_properties;
        detection_properties.skeleton = transformed_skeleton;

        pose_meta[stream_id].detections.add(ml::meta::Detection(inset_detection, detection_properties));
      } catch (const NoctuaiError &error) {
        Log::error(LOG_TAG, fmt::format("Failed to process found skeleton, reason: {}", error.what()));
      }
    }
    mosaic_idx++;
  }

  return std::optional<ml::meta::BatchMeta>(pose_meta);
}

}

