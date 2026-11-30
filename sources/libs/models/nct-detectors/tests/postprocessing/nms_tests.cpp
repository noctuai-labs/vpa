#include "nct_detectors/postprocessing/nms_runner.hpp"
#include <gtest/gtest.h>

namespace nct::ml {

struct NMSTestData {
  DetectedObjects nms_input;
  DetectedObjects expected_result;
  float iou_threshold = 0.5f;
  unsigned int max_detections = 3;
};

class NMSTest : public testing::TestWithParam<NMSTestData> {};

TEST_P(NMSTest, CheckDetectionsInPixelSpace) {
  // Given:
  auto test_data = GetParam();
  auto nms_input_cpy = DetectedObjects();
  nms_input_cpy = test_data.nms_input;  // Copy the input vector, because the NMSRunner modifies its in place

  // When:
  NMSRunner::run(nms_input_cpy, test_data.iou_threshold, test_data.max_detections);

  // Then:
  EXPECT_EQ(nms_input_cpy, test_data.expected_result);
}

INSTANTIATE_TEST_SUITE_P(
    DetectionBoxesRatioGreaterThanIOU, NMSTest,
    testing::Values(
        // Basic scenario, check if detection was left
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 1.0f, AbsoluteBox(10, 10, 100, 100), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 1.0f, AbsoluteBox(10, 10, 100, 100), RelativeBox{})},
                    0.5f,
                    3},
        // Check if near detections are removed
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.4f, AbsoluteBox(10, 10, 20, 20), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.5f, AbsoluteBox(10, 10, 20, 20), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.6f, AbsoluteBox(40, 40, 60, 60), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.6f, AbsoluteBox(40, 40, 60, 60), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.5f, AbsoluteBox(10, 10, 20, 20), RelativeBox{})},
                    0.5f,
                    3},
        // Check if detections are limited correctly
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.4f, AbsoluteBox(10, 10, 20, 20), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.5f, AbsoluteBox(20, 20, 40, 40), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.6f, AbsoluteBox(40, 40, 60, 60), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.6f, AbsoluteBox(40, 40, 60, 60), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.5f, AbsoluteBox(20, 20, 40, 40), RelativeBox{})},
                    0.5f,
                    2},
        // Check lower IoU of boxes is 0.64, smaller detection with bigger confidence
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.4f, AbsoluteBox(10, 10, 20, 20), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.5f, AbsoluteBox(11, 11, 19, 19), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.5f, AbsoluteBox(11, 11, 19, 19), RelativeBox{})},
                    0.6f,
                    2},
        // Check lower IoU of boxes is 0.64, bigger detection with smaller confidence
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(10, 10, 20, 20), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.6f, AbsoluteBox(11, 11, 19, 19), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(10, 10, 20, 20), RelativeBox{})},
                    0.6f,
                    2},
        // Empty lists, check if no exception is thrown
        NMSTestData{{}, {}, 0.5f, 3}));

INSTANTIATE_TEST_SUITE_P(
    DetectionBoxesRatioSmallerThanIOU, NMSTest,
    testing::Values(
        // small detection fully inside the biggest confidence detection
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(20, 20, 30, 30), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    0.5f,
                    3},
        // small detection on edges of the biggest confidence detection
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(10, 10, 40, 50), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    0.5f,
                    3},
        // small detection partially out of the biggest confidence detection
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(9, 9, 19, 19), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(200, 200, 205, 205), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(200, 200, 205, 205), RelativeBox{})},
                    0.6f,
                    3},
        // small detection out of the biggest confidence detection but enough out to be left
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(100, 100, 130, 130), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(200, 200, 205, 205), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(100, 100, 130, 130), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.7f, AbsoluteBox(200, 200, 205, 205), RelativeBox{})},
                    0.6f,
                    3},
        // greater confidence detection fully inside the other
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(20, 20, 30, 30), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.95f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.95f, AbsoluteBox(110, 110, 120, 120), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(20, 20, 30, 30), RelativeBox{})},
                    0.5f,
                    3},
        // the biggest confidence detection on edges of the other
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(90, 90, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.65f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(90, 90, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.65f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    0.5f,
                    3},
        // greater confidence detection partially out of the other detection
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(8, 8, 30, 30), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.95f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.95f, AbsoluteBox(110, 110, 120, 120), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(8, 8, 30, 30), RelativeBox{})},
                    0.5f,
                    3},
        // greater confidence detection partially out of the other detection but enough out to the other be left
        NMSTestData{{DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(10, 10, 110, 110), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(5, 5, 15, 15), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.95f, AbsoluteBox(110, 110, 120, 120), RelativeBox{})},
                    {DetectedObject(ObjectLabel::PERSON, 0.95f, AbsoluteBox(110, 110, 120, 120), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.9f, AbsoluteBox(5, 5, 15, 15), RelativeBox{}),
                     DetectedObject(ObjectLabel::PERSON, 0.8f, AbsoluteBox(10, 10, 110, 110), RelativeBox{})},
                    0.5f,
                    3}));
}