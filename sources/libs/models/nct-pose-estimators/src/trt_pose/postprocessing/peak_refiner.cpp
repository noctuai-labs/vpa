#include "nct_pose_estimators/trt_pose/postprocessing/peak_refiner.hpp"
#include "../logging.hpp"

#include "parse/refine_peaks.hpp"

namespace nct::ml::pose {

PeakRefiner::PeakRefiner(const TRTPoseModelConfig &model_config,
                         const TRTPosePostprocessingConfig &postprocessing_config) :
    model_config_(model_config),
    postprocessing_config_(postprocessing_config),
    validator_(model_config_, postprocessing_config_) {

}

void PeakRefiner::run(int batch_size,
                      const Tensor2D<int> &counts,
                      const Tensor4D<int> &peaks,
                      const Tensor4D<float> &cmap,
                      Tensor4D<float> &normalized_peaks) const {
  Log::debug(LOG_TAG, fmt::format("Running Peak Refiner for batch size: {}", batch_size));

  validator_.check_counts(counts, batch_size);
  validator_.check_cmap(cmap, batch_size);
  validator_.check_peaks(peaks, batch_size);
  validator_.check_normalized_peaks(normalized_peaks, batch_size);

  normalized_peaks.clear();

  const auto &cmap_res = model_config_.cmap_resolution;

  ::trt_pose::parse::refine_peaks_out_nchw(
      normalized_peaks.cpu_ptr(),
      counts.cpu_ptr(),
      peaks.cpu_ptr(),
      cmap.cpu_ptr(),
      batch_size,
      model_config_.num_body_parts,
      cmap_res.height,
      cmap_res.width,
      postprocessing_config_.max_parts_per_type,
      postprocessing_config_.window_size
  );
}

}