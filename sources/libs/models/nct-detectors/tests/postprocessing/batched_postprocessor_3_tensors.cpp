#include <gtest/gtest.h>
#include <nct_core/ml/tensor.hpp>
#include <nct_core/exceptions.hpp>
#include <nct_detectors/postprocessing/postprocessors.hpp>
#include <nct_opencv/frames/frames.hpp>

namespace nct::ml {

frames::opencv::BatchedFrames create_frames(int batch_size) {
  auto frames = std::vector<frames::opencv::Frame>();

  for (auto i = 0; i < batch_size; i++) {
    frames.emplace_back(
        Resolution(100, 100),
        frames::buffer::PixelType::UINT8_RGB,
        fmt::format("Stream_{}", i)
    );
  }

  return frames::opencv::BatchedFrames(std::move(frames));
}

class Postprocessor3OutputTensors : public ::testing::Test {
 public:
  Postprocessor3OutputTensors() {
    std::array<float, 16> boxes_back_array = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    boxes_tensor.set_cpu(boxes_back_array.data());
  }

  int batch_size = 2;
  Tensor3D<float> boxes_tensor = Tensor3D<float>(2, 2, 4);
  settings::DetectorSettingsValues detector_settings{0.7f, 0.7f, false, 15, {ObjectLabel::PERSON}};

 protected:
  std::vector<settings::DetectorSettingsValues> create_settings(unsigned int bsize) {
    return std::vector<settings::DetectorSettingsValues>(bsize, detector_settings);
  }
};

TEST_F(Postprocessor3OutputTensors, BatchSizeAllDetectionsAboveThreshold) {
  // Given:
  std::array<int, 4> class_array = {0, 0, 0, 0};
  std::array<float, 4> scores_array = {0.99f, 0.98f, 0.96f, 0.95f};

  auto classes_tensor = Tensor2D<int>(2, 2);
  classes_tensor.set_cpu(class_array.data());
  auto scores_tensor = Tensor2D<float>(2, 2);
  scores_tensor.set_cpu(scores_array.data());

  auto detections_f1 = DetectedObjects({
                                           DetectedObject(ObjectLabel::PERSON, 0.99f, AbsoluteBox(1, 1, 1, 1)),
                                           DetectedObject(ObjectLabel::PERSON, 0.98f, AbsoluteBox(1, 1, 1, 1))
                                       });

  auto detections_f2 = DetectedObjects({
                                           DetectedObject(ObjectLabel::PERSON, 0.96f, AbsoluteBox(1, 1, 1, 1)),
                                           DetectedObject(ObjectLabel::PERSON, 0.95f, AbsoluteBox(1, 1, 1, 1))
                                       });

  auto expected_result = std::vector<DetectedObjects>({detections_f1, detections_f2});

  // When:
  auto postprocessor = SeparateTensorsDetectorPostprocessor(LabelMapper::create(LabelMapperVariant::COCO80), Resolution(1, 1), true);
  auto result =
      postprocessor.run(DetectorSeparateTensors{boxes_tensor, classes_tensor, scores_tensor},
                        create_frames(batch_size),
                        create_settings(batch_size));

  //Then:
  EXPECT_EQ(result, expected_result);
}

TEST_F(Postprocessor3OutputTensors, BatchSizeAllDetectionsBellowThreshold) {
  // Given:
  std::array<int, 4> class_array = {0, 0, 0, 0};
  std::array<float, 4> scores_array = {0.1f, 0.11f, 0.12f, 0.13f};

  auto classes_tensor = Tensor2D<int>(2, 2);
  classes_tensor.set_cpu(class_array.data());
  auto scores_tensor = Tensor2D<float>(2, 2);
  scores_tensor.set_cpu(scores_array.data());

  auto expected_result = std::vector<DetectedObjects>({DetectedObjects(), DetectedObjects()});

  // When:
  auto postprocessor = SeparateTensorsDetectorPostprocessor(LabelMapper::create(LabelMapperVariant::COCO80), Resolution(1, 1), true);
  auto result =
      postprocessor.run(DetectorSeparateTensors{boxes_tensor, classes_tensor, scores_tensor},
                        create_frames(batch_size),
                        create_settings(batch_size));

  //Then:
  EXPECT_EQ(result, expected_result);
}

TEST_F(Postprocessor3OutputTensors, BatchSizeAllDetectionsMixedClassAndConfidence) {
  // Given:
  std::array<int, 4> class_array = {2, 2, 0, 0};
  std::array<float, 4> scores_array = {0.99f, 0.98f, 0.12f, 0.13f};

  auto classes_tensor = Tensor2D<int>(2, 2);
  classes_tensor.set_cpu(class_array.data());
  auto scores_tensor = Tensor2D<float>(2, 2);
  scores_tensor.set_cpu(scores_array.data());

  auto detections_f1 = DetectedObjects();
  auto detections_f2 = DetectedObjects();

  auto expected_result = std::vector<DetectedObjects>({detections_f1, detections_f2});

  // When:
  auto postprocessor = SeparateTensorsDetectorPostprocessor(LabelMapper::create(LabelMapperVariant::COCO80), Resolution(1, 1), true);
  auto result =
      postprocessor.run(DetectorSeparateTensors{boxes_tensor, classes_tensor, scores_tensor},
                        create_frames(batch_size),
                        create_settings(batch_size));

  //Then:
  EXPECT_EQ(result, expected_result);
}

TEST_F(Postprocessor3OutputTensors, InvalidBatchSize) {
  // Given:
  auto classes_tensor = Tensor2D<int>(2, 2);
  auto scores_tensor = Tensor2D<float>(2, 2);

  // When:
  auto postprocessor = SeparateTensorsDetectorPostprocessor(LabelMapper::create(LabelMapperVariant::COCO80), Resolution(1, 1), true);

  //Then:
  EXPECT_THROW(
      auto result =
               postprocessor.run(DetectorSeparateTensors{boxes_tensor, classes_tensor, scores_tensor},
                                 create_frames(batch_size + 3),
                                 create_settings(batch_size)
               ), InvalidArgument
  );
}
}

