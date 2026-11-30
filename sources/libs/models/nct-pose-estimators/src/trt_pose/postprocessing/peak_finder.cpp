#include "nct_pose_estimators/trt_pose/postprocessing/peak_finder.hpp"
#include "parse/find_peaks.hpp"

namespace nct::ml::pose {

PeakFinder::PeakFinder(const TRTPoseModelConfig &model_config, const TRTPosePostprocessingConfig &postprocessing_config)
    : model_config_(model_config),
      postprocessing_config_(postprocessing_config),
      validator_(model_config_, postprocessing_config_) {

}
void PeakFinder::run(int batch_size,
                     const Tensor4D<float> &cmap,
                     Tensor2D<int> &counts,
                     Tensor3D<float> &peak_confidences,
                     Tensor4D<int> &peaks) const {

  validator_.check_cmap(cmap, batch_size);
  validator_.check_counts(counts, batch_size);
  validator_.check_peak_confidences(peak_confidences, batch_size);
  validator_.check_peaks(peaks, batch_size);

  counts.clear();
  peaks.clear();
  peak_confidences.clear();

  const auto &cmap_res = model_config_.cmap_resolution;

  ::trt_pose::parse::find_peaks_out_nchw(
      counts.cpu_ptr(),
      peaks.cpu_ptr(),
      peak_confidences.cpu_ptr(),
      cmap.cpu_ptr(),
      batch_size,
      model_config_.num_body_parts,
      cmap_res.height,
      cmap_res.width,
      postprocessing_config_.max_parts_per_type,
      postprocessing_config_.peak_threshold,
      postprocessing_config_.window_size);
}

}