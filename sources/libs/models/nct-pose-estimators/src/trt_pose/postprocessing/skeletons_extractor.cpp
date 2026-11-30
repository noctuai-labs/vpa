#include "nct_pose_estimators/trt_pose/postprocessing/skeletons_extractor.hpp"
#include "../logging.hpp"

namespace nct::ml::pose {

SkeletonsExtractor::SkeletonsExtractor(const TRTPoseModelConfig &model_config,
                                       const TRTPosePostprocessingConfig &postprocessing_config) :
    model_config_(model_config),
    postprocessing_config_(postprocessing_config),
    validator_(model_config_, postprocessing_config_) {

}

std::vector<Skeletons> SkeletonsExtractor::run(int batch_size,
                                               const Tensor4D<float> &normalized_peaks,
                                               const Tensor3D<int> &objects,
                                               const Tensor1D<int> &object_counts,
                                               const Tensor3D<float> &peak_confidences) const {
  Log::debug(LOG_TAG, fmt::format("Running skeletons extractor on the batch of: {}", batch_size));

  validator_.check_normalized_peaks(normalized_peaks, batch_size);
  validator_.check_objects(objects, batch_size);
  validator_.check_object_counts(object_counts, batch_size);
  validator_.check_peak_confidences(peak_confidences, batch_size);

  auto skeletons_batch = std::vector<Skeletons>(batch_size);

  for (auto i = 0; i < batch_size; i++) {
    skeletons_batch[i] = run_on_single_frame(normalized_peaks[i], objects[i], object_counts[i], peak_confidences[i]);
  }
  return skeletons_batch;
}

Skeletons SkeletonsExtractor::run_on_single_frame(const Tensor3D<float> &normalized_peaks,
                                                  const Tensor2D<int> &objects,
                                                  const int &object_counts,
                                                  const Tensor2D<float> &peak_confidences) const {
  auto skeletons = Skeletons(object_counts);

  for (auto skeleton_idx = 0; skeleton_idx < object_counts; skeleton_idx++) {
    auto &skeleton = skeletons[skeleton_idx];

    auto skeleton_points =  Skeleton::SkeletonPoints();

    for (auto joint_idx = 0; joint_idx < model_config_.num_body_parts; joint_idx++) {
      auto person_in_peaks = objects[skeleton_idx][joint_idx];
      if (person_in_peaks >= 0) {
        const auto &coords = normalized_peaks[joint_idx][person_in_peaks];

        auto x = static_cast<int>(coords[1] * static_cast<float>(model_config_.input_resolution.width));
        auto y = static_cast<int>(coords[0] * static_cast<float>(model_config_.input_resolution.height));
        auto confidence = peak_confidences[joint_idx][person_in_peaks];

        skeleton_points[joint_idx] = SkeletonPoint{Point(x, y), confidence};
      }
    }
    skeletons[skeleton_idx] = Skeleton(std::move(skeleton_points));
  }

  return skeletons;
}

}