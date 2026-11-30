#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include "nct_firesmoke_classifers/efficientnet_b1/tools/cam_box_cutter.hpp"

namespace nct::ml::firesmoke::cams {

float CamBoxCutter::cam_median(const cv::Mat& cam) {
  auto flattened = std::vector<uint8_t>();
  flattened.reserve(cam.size().height * cam.size().width);

  if (cam.isContinuous()) {
    flattened.assign(cam.data, cam.data + (cam.cols * cam.rows));
  }
  else {
    for (int row = 0; row < cam.rows; row++) {
      for (int column = 0; column < cam.cols; column++) {
        flattened.push_back(cam.at<uint8_t>(row, column));
      }
    }
  }
  std::sort(flattened.begin(), flattened.end());

  if (flattened.size() % 2 == 0) {
    return (static_cast<float>(flattened[flattened.size() / 2]) + static_cast<float>(flattened[flattened.size() / 2 - 1])) / 2;
  } else {
    return static_cast<float>(flattened[flattened.size() / 2]);
  }
}

cv::Mat CamBoxCutter::create_cam(const cv::Mat &fire_cam, const cv::Mat &smoke_cam) {
  auto cam = cv::Mat(fire_cam.rows, fire_cam.cols, fire_cam.type());
  cv::max(fire_cam, smoke_cam, cam);

  double min, max;
  cv::minMaxLoc(cam, &min, &max);

  cam = cam - min;
  cam = cam / max;
  cam = cam * 255.0;
  cam.convertTo(cam, CV_8UC1);
  return cam;
}

std::optional<AbsoluteBox> CamBoxCutter::get_fire_suspect_box(
    const Resolution &resolution,
    const cv::Mat &fire_cam,
    const cv::Mat &smoke_cam,
    float thresholded_cam_median_multiplier
) {

  auto cam = create_cam(fire_cam, smoke_cam);
  auto median = cam_median(cam);
  auto threshold = thresholded_cam_median_multiplier * median;
  cv::threshold(cam, cam, threshold, 255, cv::THRESH_BINARY);
  cv::dilate(cam, cam, cv::Mat()); // 3x3 kernel is used.

  auto contours = std::vector<std::vector<cv::Point>>();
  cv::findContours(cam, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

  auto contour = max_contour(contours);
  if (!contour.has_value()) {
    return std::nullopt;
  }
  auto rectangle = cv::boundingRect(contour.value());
  auto box = AbsoluteBox(AbsolutePoint(rectangle.x, rectangle.y), rectangle.width, rectangle.height);

  auto cam_size = Resolution(cam.size().width, cam.size().height);
  return scale_to_frame_coordinates(box, resolution, cam_size);

}

std::optional<std::vector<cv::Point>> CamBoxCutter::max_contour(const std::vector<std::vector<cv::Point>> &contours) {
  auto max_area_so_far = 0.0;
  auto max_contour = std::vector<cv::Point>();

  for (const auto &contour : contours) {
    auto area = cv::contourArea(contour);
    if (area > max_area_so_far) {
      max_area_so_far = area;
      max_contour = contour;
    }
  }

  if (max_area_so_far > 0.0) {
    return max_contour;
  } else {
    return std::nullopt;
  }

}
AbsoluteBox CamBoxCutter::scale_to_frame_coordinates(
    const AbsoluteBox &box, Resolution frame_size, Resolution cam_size
) {
  auto y1 = (frame_size.height * box.y1) / cam_size.height;
  auto x1 = (frame_size.width * box.x1) / cam_size.width;
  auto y2 = (frame_size.height * box.y2) / cam_size.height - 1;
  auto x2 = (frame_size.width * box.x2) / cam_size.width - 1;

  return AbsoluteBox(x1, y1, x2, y2);
}

}
