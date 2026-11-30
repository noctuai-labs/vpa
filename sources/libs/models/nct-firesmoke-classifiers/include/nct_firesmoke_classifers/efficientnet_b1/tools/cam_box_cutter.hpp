#pragma once
#include <optional>
#include <nct_core/geometry/primitives.hpp>
#include <opencv2/core/mat.hpp>

namespace nct::ml::firesmoke::cams {

class CamBoxCutter {
 public:
  static std::optional<AbsoluteBox> get_fire_suspect_box(
      const Resolution& resolution,
      const cv::Mat& fire_cam,
      const cv::Mat& smoke_cam,
      float thresholded_cam_median_multiplier=2.3
  );

 private:
  static cv::Mat create_cam(const cv::Mat& fire_cam, const cv::Mat& smoke_cam);
  static std::optional<std::vector<cv::Point>> max_contour(const std::vector<std::vector<cv::Point>>& contours);
  static AbsoluteBox scale_to_frame_coordinates(const AbsoluteBox& box, Resolution frame_size, Resolution cam_size);
  static float cam_median(const cv::Mat& cam);

};
}