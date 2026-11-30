#include "nct_pose_estimators/trt_pose/postprocessing/skeletons_filter.hpp"
#include "../logging.hpp"

namespace nct::ml::pose {

std::vector<Skeletons> SkeletonsFilter::run(const std::vector<Skeletons> &skeletons,
                                            const std::vector<PostprocessingParams> &params) const {
  if (skeletons.size() != params.size()) {
    throw InvalidArgument(fmt::format("Postprocessing requires params to be equal skeletons bach size. Got {} and {}",
                                      skeletons.size(),
                                      params.size()));
  }

  Log::debug(LOG_TAG, fmt::format("Running skeletons filter on batch size of : {}", skeletons.size()));

  auto result = std::vector<Skeletons>(skeletons.size());

  for (int i = 0; i < skeletons.size(); i++) {
    result[i] = filter_skeletons(skeletons[i], params[i]);
  }

  return result;
}

Skeletons SkeletonsFilter::filter_skeletons(const Skeletons &skeletons,
                                            const PostprocessingParams &params) const {

  auto skeletons_above_confidence = Skeletons();
  std::copy_if(skeletons.begin(),
               skeletons.end(),
               std::back_inserter(skeletons_above_confidence),
               [&params](const Skeleton &skeleton) {
                 return skeleton.score_sum >= params.min_total_confidence;
               }
  );

  std::sort(skeletons_above_confidence.begin(), skeletons_above_confidence.end(),
            [](const Skeleton &s1, const Skeleton &s2) {
              return s1.score_sum > s2.score_sum;
            }
  );

  auto num_returned = std::min(params.max_skeletons, static_cast<int>(skeletons_above_confidence.size()));

  return Skeletons(skeletons_above_confidence.begin(), skeletons_above_confidence.begin() + num_returned);
}

}
