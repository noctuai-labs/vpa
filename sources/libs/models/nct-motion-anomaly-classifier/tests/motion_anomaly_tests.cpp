//
// Created by mkuprowski on 08.09.22.
//
#include <gtest/gtest.h>
#include <nct_core/tests/assets.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/batch_buffer.hpp>
#include <nct_core/frames/frames.hpp>
#include <nct_motion_anomaly_classifier/motion_anomaly_detector.hpp>
#include <nct_motion_anomaly_classifier/data_structs.hpp>
#include <nct_json/json.hpp>

using namespace nct::frames::opencv;
using namespace nct::ml::motion_anomaly;

namespace nct::ml::motion_anomaly {

struct TestEntry {
  nct::RelativeBox detection_box_;
  int32_t class_id{-1};
  double anomaly_score_{0.0};
  float confidence_{0.0};
  bool is_valid_{false};
};

class TestSetReader {
 public:
  TestSetReader() {
    nct::test::AssetPathResolver path_resolver_;
    auto resolved_path = path_resolver_.resolve("anomalies_dump.json");
    std::ifstream f(resolved_path);
    auto json_file = nlohmann::json::parse(f);
    auto inference_res = json_file.at("model_inference_result");
    auto predictions = inference_res.at("inference_predictions_per_video");
    auto frame_predictions = predictions.at(
        "anomaly_appearance-and-motion_vehicles_no-humans_truckmixer_no-precipitation-light_cam1-h865_0100");

    for (auto &anomaly_entry : frame_predictions) {
      TestEntry test_entry;

      for (auto &anomaly : anomaly_entry) {
        if (anomaly.contains("yolo_ann")) {
          auto &detection = anomaly.at("yolo_ann");
          test_entry.class_id = detection.at("class_id").get<int>();
          test_entry.anomaly_score_ = anomaly.at("anomality").get<double>();
          test_entry.is_valid_ = true;
          test_entry.confidence_ = detection.at("conf").get<float>();

          float x_center = detection.at("xc").get<float>();
          float y_center = detection.at("yc").get<float>();
          float width = detection.at("w").get<float>();
          float height = detection.at("h").get<float>();
          test_entry.detection_box_ =
              RelativeBox(
                  RelativePoint(
                      static_cast<float>(x_center - (width / 2)),
                      static_cast<float>(y_center - (height / 2))
                  ),
                  width,
                  height);
        }
      }
      anomaly_test_readouts_.push_back(test_entry);
    }
  }
  TestEntry get_result_for_image(uint32_t image_ID) {
    return anomaly_test_readouts_.at(image_ID);
  }

 private:
  std::vector<TestEntry> anomaly_test_readouts_;
};

class MockBuffer : public IBatchBuffer {
 public:
  explicit MockBuffer(std::vector<Frame> &&cv_frames, meta::Detections &&detections = meta::Detections()) {
    frames_ = std::move(cv_frames);
    frame_meta_ = meta::FrameMeta(
        meta::FrameProperties(),
        std::move(detections)
    );
  };

  virtual uint32_t get_batch_size() const override { return 1; };

  virtual void merge_meta(const meta::BatchMeta &new_metadata) override {
    return;
  };

  virtual meta::BatchMeta read_meta() const override {
    auto meta_map = meta::StreamKeyMetaMap();
    meta_map[meta::StreamKey{0, "streamUUID"}] = frame_meta_;

    return meta::BatchMeta(std::move(meta_map));
  };

  virtual std::shared_ptr<nct::frames::IBatchedFrames> get_frames() override {
    return std::make_shared<BatchedFrames>(std::move(frames_));
  };

 private:
  std::vector<Frame> frames_;
  meta::FrameMeta frame_meta_;
};

class MotionAnomalyTest : public ::testing::Test {
 public:
  MotionAnomalyTest() = default;

 protected:
  nct::test::AssetPathResolver path_resolver_;
};

TEST_F(MotionAnomalyTest, CanCorrectlyPredictAnomaly) {

  const float x_center = 0.855469f;
  const float y_center = 0.449074f;
  const float width = 0.282813f;
  const float height = 0.32963f;

  auto current_frame = Frame(path_resolver_.resolve("frame71.jpg"),"frame_71");

  meta::Detections detections;
  nct::RelativeBox
      relative_box(nct::Point<float>(x_center - (width / 2), y_center - (height / 2)), width, height);
  auto absolute_box = relative_box * current_frame.get_resolution();
  detections.add(meta::Detection(0, DetectedObject(static_cast<ObjectLabel>(7), 0.851075f, absolute_box)));

  BatchedFrames current_batch({current_frame});
  BatchedFrames previous_batch({Frame(path_resolver_.resolve("frame70.jpg"),"frame_70")});

  MotionAnomalyDetector detector(1);
  auto result = detector.classify(current_batch, previous_batch, detections);
  const auto &anomaly_score = result[0][0]; //There's just one frame and one detection we can do it like so
  EXPECT_TRUE(anomaly_score.is_anomaly_);
}

TEST_F(MotionAnomalyTest, CanProduceAccurateResults) {

  const float x_center = 0.855469f;
  const float y_center = 0.449074f;
  const float width = 0.282813f;
  const float height = 0.32963f;

  auto current_frame = Frame(path_resolver_.resolve("frame71.jpg"), "frame_71");

  meta::Detections detections;
  nct::RelativeBox
      relative_box(nct::Point<float>(x_center - (width / 2), y_center - (height / 2)), width, height);
  auto absolute_box = relative_box * current_frame.get_resolution();
  detections.add(meta::Detection(0, DetectedObject(static_cast<ObjectLabel>(7), 0.851075f, absolute_box)));

  BatchedFrames current_batch({current_frame});
  BatchedFrames previous_batch({Frame(path_resolver_.resolve("frame70.jpg"),"frame_70")});
  MotionAnomalyDetector detector(1);
  auto result = detector.classify(current_batch, previous_batch, detections);
  const auto &anomaly_score = result[0][0]; //There's just one frame and one detection we can do it like so
  EXPECT_TRUE(anomaly_score.is_anomaly_);
  EXPECT_NEAR(anomaly_score.anomaly_distance_, 12.708947250440833, 1.0);
}

TEST_F(MotionAnomalyTest, ProducesLowErrorAcrossFrames) {
  TestSetReader test_set_reader;
  double average_deviation{0.0};
  float average_percentage_error{0.0};
  uint8_t denominator{0};
  float anomaly_threshold;

  MotionAnomalyDetector detector(1);
  for (auto frame_idx = 71; frame_idx < 87; frame_idx++) {

    auto current_frame = Frame(path_resolver_.resolve(fmt::format("frame{}.jpg", frame_idx)),fmt::format("frame_{}",frame_idx));
    auto previous_frame = Frame(path_resolver_.resolve(fmt::format("frame{}.jpg", frame_idx - 1)),fmt::format("frame_{}",frame_idx-1));

    const auto &test_results = test_set_reader.get_result_for_image(frame_idx);
    if (!test_results.is_valid_)
      continue;

    meta::Detections detections;
    auto absolute_box = test_results.detection_box_ * current_frame.get_resolution();
    detections.add(meta::Detection(0,
                                   DetectedObject(static_cast<ObjectLabel>(7),
                                                  test_results.confidence_,
                                                  absolute_box)));

    BatchedFrames current_batch({current_frame});
    BatchedFrames previous_batch({previous_frame});

    auto result = detector.classify(current_batch, previous_batch, detections);
    const auto &anomaly_score = result[0][0]; //There's just one frame and one detection we can do it like so

    const double deviation = std::abs(anomaly_score.anomaly_distance_ - test_results.anomaly_score_);
    average_deviation += deviation;
    const float percentage_error = deviation / test_results.anomaly_score_ * 100.0f;
    average_percentage_error += percentage_error;
    anomaly_threshold = detector.get_anomaly_threshold();
    denominator++;
  }

  average_deviation /= (double) denominator;
  average_percentage_error /= (float) denominator;
  EXPECT_LT(average_deviation, 1.0);
  EXPECT_LT(average_percentage_error, 5.2);
  EXPECT_LT(average_deviation, anomaly_threshold);

}

}