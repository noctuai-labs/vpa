#include <gtest/gtest.h>
#include <opencv2/core/cuda.hpp>

#include <nct_opencv/frames/transformers/resizer.hpp>
#include "nct_opencv/frames/frames.hpp"

namespace nct::frames::opencv {

// https://stackoverflow.com/a/44218701/10617503
bool are_equal(const cv::Mat &lhs, const cv::Mat &rhs) {
    return !static_cast<bool>(cv::norm(lhs, rhs, cv::NORM_L1));
}

#define RED {255, 0, 0}
#define GRAY {114, 114, 114}
#define BLACK {0, 0, 0}

TEST(MaintainAspectRatioBottomRightPad, shouldResizeImageWithRightPad) {
    constexpr auto target_rows = 5;
    constexpr auto target_cols = 7;

    cv::cuda::GpuMat source_image(10, 10, CV_8UC3, cv::Vec3d(RED));
    cv::cuda::GpuMat destination_image(target_rows, target_cols, CV_8UC3, cv::Vec3d(BLACK));

    unsigned char expected_data[target_rows][target_cols][3] = {
            {RED, RED, RED, RED, RED, GRAY, GRAY},
            {RED, RED, RED, RED, RED, GRAY, GRAY},
            {RED, RED, RED, RED, RED, GRAY, GRAY},
            {RED, RED, RED, RED, RED, GRAY, GRAY},
            {RED, RED, RED, RED, RED, GRAY, GRAY}
    };
    cv::Mat expected_mat = cv::Mat(target_rows, target_cols, CV_8UC3, expected_data);

    nct::frames::opencv::Frame input_frame{source_image,"test_stream"};
    nct::frames::opencv::Frame output_frame{destination_image,"test_stream"};
    auto resizer = MaintainAspectRatioBottomRightPadResizer();
    resizer.resize(input_frame, output_frame, Interpolation::BILINEAR);

    // Move output_frame to CPU for comparison
    cv::Mat result;
    output_frame.get_frame_data().download(result);

    ASSERT_EQ(result.cols, target_cols);
    ASSERT_EQ(result.rows, target_rows);
    ASSERT_TRUE(are_equal(result, expected_mat));
}

TEST(MaintainAspectRatioBottomRightPad, shouldResizeImageWithBottomPad) {
    constexpr auto target_rows = 7;
    constexpr auto target_cols = 5;

    cv::cuda::GpuMat source_image(10, 10, CV_8UC3, cv::Vec3d(RED)); //NOLINT
    cv::cuda::GpuMat destination_image(target_rows, target_cols, CV_8UC3, cv::Vec3d(BLACK)); //NOLINT
    unsigned char expected_data[target_rows][target_cols][3] = {
            {RED,  RED,  RED,  RED,  RED},
            {RED,  RED,  RED,  RED,  RED},
            {RED,  RED,  RED,  RED,  RED},
            {RED,  RED,  RED,  RED,  RED},
            {RED,  RED,  RED,  RED,  RED},
            {GRAY, GRAY, GRAY, GRAY, GRAY},
            {GRAY, GRAY, GRAY, GRAY, GRAY}
    };
    cv::Mat expected_mat = cv::Mat(target_rows, target_cols, CV_8UC3, expected_data);

    opencv::Frame input_frame{source_image,"test_stream"};
    opencv::Frame output_frame{destination_image,"test_stream"};
    auto resizer = MaintainAspectRatioBottomRightPadResizer();
    resizer.resize(input_frame, output_frame, Interpolation::BILINEAR);

    // Move output_frame to CPU for comparison
    cv::Mat result;
    output_frame.get_frame_data().download(result);

    ASSERT_EQ(result.cols, target_cols);
    ASSERT_EQ(result.rows, target_rows);
    ASSERT_TRUE(are_equal(result, expected_mat));
}

TEST(MaintainAspectRatioBottomRightPad, shouldCorrectlyRoundX2Y2Values) {
    // This specific shape combination will force rounding (floor) of y2 in calculate_content_placement
    // in case of non-floor rounding the padding starts too late, and we might introduce 1 additional row of data.
    // E.g. in example below the rows would be: 4x red + 1x gray instead of correct 3x red  + 2x gray.
    // (now that I think of it the former should be preferred, as 1 row of data is more valuable than 1 row of noise,
    // but if we want to reproduce original repo results we should stick to their implementation)
    constexpr auto target_rows = 5;
    constexpr auto target_cols = 7;
    cv::cuda::GpuMat source_image(11, 20, CV_8UC3, cv::Vec3d(RED)); //NOLINT
    cv::cuda::GpuMat destination_image(target_rows, target_cols, CV_8UC3, cv::Vec3d(BLACK)); //NOLINT
    unsigned char expected_data[target_rows][target_cols][3] = {
            {RED,  RED,  RED,  RED,  RED, RED, RED},
            {RED,  RED,  RED,  RED,  RED, RED, RED},
            {RED,  RED,  RED,  RED,  RED, RED, RED},
            {GRAY, GRAY, GRAY, GRAY, GRAY, GRAY, GRAY},
            {GRAY, GRAY, GRAY, GRAY, GRAY, GRAY, GRAY}

    };
    cv::Mat expected_mat = cv::Mat(target_rows, target_cols, CV_8UC3, expected_data);

    opencv::Frame input_frame{source_image,"test_stream"};
    opencv::Frame output_frame{destination_image,"test_stream"};
    auto resizer = MaintainAspectRatioBottomRightPadResizer();
    resizer.resize(input_frame, output_frame, Interpolation::BILINEAR);

    // Move output_frame to CPU for comparison
    cv::Mat result;
    output_frame.get_frame_data().download(result);

    ASSERT_EQ(result.cols, target_cols);
    ASSERT_EQ(result.rows, target_rows);
    ASSERT_TRUE(are_equal(result, expected_mat));
}

}