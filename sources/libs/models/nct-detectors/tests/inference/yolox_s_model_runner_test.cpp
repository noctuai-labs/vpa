#include <gtest/gtest.h>

#include <nct_detectors/model_runner_factory.hpp>
#include <nct_core/tests/assets.hpp>
#include "nct_opencv/frames/frames.hpp"
#include <fmt/ostream.h>

namespace nct {

using ml::ObjectLabel;
using ml::DetectedObject;
using ml::DetectedObjects;

struct Observation {
  std::string path;
  DetectedObjects expected_objects;
};

constexpr float DETECTION_THRESHOLD = 0.45f;
constexpr float IOU_THRESHOLD = 0.45f;
constexpr bool USE_HISTORY = false;
constexpr int MAX_DETECTIONS = 15;
const std::unordered_set<ml::ObjectLabel> PEOPLE_ONLY_CLASSES = {ObjectLabel::PERSON};
const std::unordered_set<ml::ObjectLabel>
    PEOPLE_HOSPILAL_CLASSES = {ObjectLabel::PERSON, ObjectLabel::HUMAN_HEAD, ObjectLabel::BED};
struct TestCaseParams {
  std::string description;
  std::string detector_type;
  std::vector<Observation> observations;
  std::unordered_set<ObjectLabel> labels;
  float detection_score_tolerance;
  float iou_threshold;
};

void check_detections(DetectedObjects actual,
                      DetectedObjects expected,
                      float confidence_tolerance,
                      float iou_threshold) {
  auto count = expected.size();
  EXPECT_EQ(actual.size(), expected.size());

  for (auto i = 0; i < count; i++) {
    auto &ref = expected[i];
    auto best_match = std::max_element(
        actual.begin(),
        actual.end(),
        [&ref](DetectedObject &obj1, DetectedObject &obj2) -> bool {
          return AbsoluteBox::iou(ref.bbox, obj1.bbox) < AbsoluteBox::iou(ref.bbox, obj2.bbox);
        }
    );

    Log::info(fmt::format("Expected: [label: {}, conf: {}, box: {}], Actual: [label: {}, conf: {}, box: {}]. IoU: {}",
                          ref.label,
                          ref.confidence,
                          ref.bbox,
                          best_match->label,
                          best_match->confidence,
                          best_match->bbox,
                          AbsoluteBox::iou(best_match->bbox, ref.bbox)));
    EXPECT_NEAR(best_match->confidence, ref.confidence, confidence_tolerance);
    EXPECT_GT(AbsoluteBox::iou(best_match->bbox, ref.bbox), iou_threshold);
    EXPECT_EQ(best_match->label, ref.label);
    actual.erase(best_match);
  }

  EXPECT_TRUE(actual.empty()); // empty means that all expected boxes were found.
}

class DetectorTest : public ::testing::TestWithParam<TestCaseParams> {
 protected:
  CUDAParameters cuda_parameters_ = CUDAParameters(0);
  test::AssetPathResolver path_resolver_;
};

TEST_P(DetectorTest, CheckReproducingResults) {
//  given:
  auto params = GetParam();
  auto model_runner = ml::DetectorModelRunnerFactory::create(cuda_parameters_, params.detector_type);

  std::vector<frames::opencv::Frame> opencv_frames;
  std::transform(
      params.observations.begin(),
      params.observations.end(),
      std::back_inserter(opencv_frames),
      [this](const Observation &observation) {
        return frames::opencv::Frame(path_resolver_.resolve(observation.path), "stream_id");
      }
  );
  auto batched_frames = frames::opencv::BatchedFrames(std::move(opencv_frames));

  auto settings = std::vector<settings::DetectorSettingsValues>(params.observations.size(),
                                                                settings::DetectorSettingsValues(
                                                                    DETECTION_THRESHOLD,
                                                                    IOU_THRESHOLD,
                                                                    USE_HISTORY,
                                                                    MAX_DETECTIONS,
                                                                    params.labels
                                                                ));

//  when:

  auto batched_detections = model_runner->detect_objects(batched_frames, settings);

  const auto batch_size = params.observations.size();
  ASSERT_EQ(batched_detections.size(), batch_size);

  for (auto i = 0; i < batch_size; i++) {
    check_detections(batched_detections[i],
                     params.observations[i].expected_objects,
                     params.detection_score_tolerance,
                     params.iou_threshold);
  }
}
INSTANTIATE_TEST_SUITE_P(
    YoloXHealthcareDetectorTests,
    DetectorTest,
    testing::Values(
        TestCaseParams{
            "Check YoloV5s healthcare model",
            "BedExit",
            std::vector<Observation>({
                                         Observation{
                                             "healthcare/frame_024048.jpg",
                                             DetectedObjects(
                                                 {
                                                     DetectedObject(ObjectLabel::PERSON, 0.9574737548828125, AbsoluteBox(419, 385, 872, 1075)),
                                                     DetectedObject(ObjectLabel::PERSON, 0.9203884601593018, AbsoluteBox(823, 117, 1087, 816)),
                                                     DetectedObject(ObjectLabel::PERSON, 0.896547257900238, AbsoluteBox(966, 45, 1159, 594)),
                                                     DetectedObject(ObjectLabel::BED, 0.8721750378608704, AbsoluteBox(983, 77, 1565, 515)),
                                                     DetectedObject(ObjectLabel::HUMAN_HEAD, 0.8478378653526306, AbsoluteBox(1025, 44, 1116, 187)),
                                                     DetectedObject(ObjectLabel::HUMAN_HEAD, 0.8242188096046448, AbsoluteBox(850, 118, 956, 264)),
                                                     DetectedObject(ObjectLabel::HUMAN_HEAD, 0.8091493248939514, AbsoluteBox(444, 388, 634, 621)),
                                                 }
                                             )
                                         },
                                         Observation{
                                             "healthcare/frame_048464.jpg",
                                             DetectedObjects(
                                                 {
                                                   // confidence too low
//                                                    DetectedObject(ObjectLabel::BED, 0.3492925465106964, AbsoluteBox(237, 374, 422, 597)),
//                                                    DetectedObject(ObjectLabel::BED, 0.2581173777580261, AbsoluteBox(245, 383, 1014, 816))
                                                 }
                                             )
                                         },
                                         Observation{
                                             "healthcare/frame_064020.jpg",
                                             DetectedObjects(
                                                 {
                                                     DetectedObject(ObjectLabel::PERSON, 0.9449098706245422, AbsoluteBox(725, 393, 1095, 997)),
                                                     DetectedObject(ObjectLabel::BED, 0.9394977688789368, AbsoluteBox(22, 375, 564, 948)),
                                                     DetectedObject(ObjectLabel::HUMAN_HEAD, 0.6229866743087769, AbsoluteBox(961, 394, 1091, 538))
                                                 }
                                             )
                                         },
                                         Observation{
                                             "healthcare/frame_067352.jpg",
                                             DetectedObjects(
                                                 {
                                                   DetectedObject(ObjectLabel::PERSON, 0.938194990158081, AbsoluteBox(231, 257, 634, 889)),
                                                   DetectedObject(ObjectLabel::PERSON, 0.5437608957290649, AbsoluteBox(0, 899, 302, 1078)),
                                                   DetectedObject(ObjectLabel::HUMAN_HEAD, 0.6827781796455383, AbsoluteBox(239, 262, 375, 402))
                                                 }
                                             )
                                         },
                                         Observation{
                                             "healthcare/frame_118880.jpg",
                                             DetectedObjects(
                                                 {
                                                    DetectedObject(ObjectLabel::PERSON, 0.9489141702651978, AbsoluteBox(1526, 359, 1918, 1077)),
                                                    DetectedObject(ObjectLabel::PERSON, 0.9303988218307495, AbsoluteBox(1, 663, 202, 1081)),
                                                    DetectedObject(ObjectLabel::PERSON, 0.9292058944702148, AbsoluteBox(323, 308, 596, 759)),
                                                    DetectedObject(ObjectLabel::PERSON, 0.9285259246826172, AbsoluteBox(722, 710, 1361, 973)),
                                                    DetectedObject(ObjectLabel::PERSON, 0.9241598844528198, AbsoluteBox(933, 33, 1145, 597)),
                                                    DetectedObject(ObjectLabel::PERSON, 0.9140675067901611, AbsoluteBox(671, 39, 857, 577)),
                                                    DetectedObject(ObjectLabel::BED, 0.9001074433326721, AbsoluteBox(77, 475, 549, 959)),
                                                    DetectedObject(ObjectLabel::HUMAN_HEAD, 0.8848603963851929, AbsoluteBox(1727, 359, 1917, 613)),
                                                    DetectedObject(ObjectLabel::HUMAN_HEAD, 0.8480384349822998, AbsoluteBox(366, 307, 459, 421)),
                                                    DetectedObject(ObjectLabel::HUMAN_HEAD, 0.7748387455940247, AbsoluteBox(703, 42, 770, 136)),
                                                    DetectedObject(ObjectLabel::HUMAN_HEAD, 0.7738904356956482, AbsoluteBox(726, 722, 846, 819)),
                                                    DetectedObject(ObjectLabel::HUMAN_HEAD, 0.7353612780570984, AbsoluteBox(973, 31, 1054, 129)),
                                                    DetectedObject(ObjectLabel::HUMAN_HEAD, 0.5477920174598694, AbsoluteBox(0, 671, 84, 852))
                                                 }
                                             )
                                         },
                                         Observation{
                                             "healthcare/vlcsnap-2023-03-09-13h23m48s308.png",
                                             DetectedObjects(
                                                 {
                                                     DetectedObject(ObjectLabel::PERSON, 0.6563499569892883, AbsoluteBox(437, 696, 705, 1058)),
                                                     DetectedObject(ObjectLabel::BED, 0.9244679808616638, AbsoluteBox(576, 415, 1124, 1078))
                                                 }
                                             )
                                         },
                                         Observation{
                                             "healthcare/vlcsnap-2023-03-09-13h23m53s310.png",
                                             DetectedObjects(
                                                 {
                                                     DetectedObject(ObjectLabel::PERSON, 0.7509602308273315, AbsoluteBox(434, 694, 713, 1061)),
                                                     DetectedObject(ObjectLabel::BED, 0.9263608455657959, AbsoluteBox(532, 422, 1123, 1079))
                                                 }
                                             )
                                         }
                                     }),
            PEOPLE_HOSPILAL_CLASSES,
            0.1f,
            0.86f
        },
        TestCaseParams{
            "Check YoloX S original weights - only people detections",
            "yolov5S",
            std::vector<Observation>({
                                         Observation{
                                             "2_people_all_items_changed.jpg",
                                             DetectedObjects(
                                                 {
                                                     DetectedObject(ObjectLabel::PERSON, 0.9234359860420227f, AbsoluteBox(912, 212, 1124, 706)),
                                                     DetectedObject(ObjectLabel::PERSON,0.9031174778938293, AbsoluteBox(334, 222, 478, 699))
                                                 }
                                             )
                                         }
                                     }),
            PEOPLE_ONLY_CLASSES,
            0.005f,
            0.95f
        }
    )
);
}