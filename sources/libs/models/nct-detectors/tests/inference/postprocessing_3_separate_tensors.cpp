#include <gtest/gtest.h>
#include "nct_detectors/postprocessing/postprocessors.hpp"
#include "nct_detectors/postprocessing/label_mapper.hpp"
#include "nct_core/tests/assets.hpp"
#include "nct_opencv/frames/frames.hpp"

namespace nct::ml {

class DetectorPostprocessingTest : public ::testing::Test {
 public:
  test::AssetPathResolver path_resolver_;
};

TEST_F(DetectorPostprocessingTest, CheckOnRealData) {
//  given:
  constexpr int model_boxes_no = 4389;

  const auto postprocessor = SeparateTensorsDetectorPostprocessor(
      LabelMapper::create(LabelMapperVariant::BedExit5),
      Resolution(352, 608),
      false);

  auto parameters = settings::DetectorSettingsValues(
      0.5f,
      0.5f,
      false,
      15,
      std::unordered_set<ml::ObjectLabel>({ml::ObjectLabel::PERSON, ml::ObjectLabel::HUMAN_HEAD, ml::ObjectLabel::BED})
  );

  auto boxes_ref = Tensor2D<float>(model_boxes_no, 4);
  boxes_ref.load(path_resolver_.resolve("healthcare_bin/boxes.bin"));

  auto classes_ref = Tensor1D<int>(model_boxes_no);
  classes_ref.load(path_resolver_.resolve("healthcare_bin/classes.bin"));

  auto scores_ref = Tensor1D<float>(model_boxes_no);
  scores_ref.load(path_resolver_.resolve("healthcare_bin/scores.bin"));

  auto frame = nct::frames::opencv::Frame(Resolution(1920, 1080), frames::buffer::PixelType::UINT8_RGB, "stream1");
// when:
  auto detections = postprocessor.run(boxes_ref, classes_ref, scores_ref, frame, parameters);

//  then:
  EXPECT_EQ(detections.size(), 13);

  auto expected = std::vector<DetectedObject>({
                                                  DetectedObject(ObjectLabel::PERSON, 0.9489141702651978, AbsoluteBox(483, 113, 607, 341)),
                                                  DetectedObject(ObjectLabel::PERSON, 0.9303988218307495, AbsoluteBox(0, 210, 64, 342)),
                                                  DetectedObject(ObjectLabel::PERSON, 0.9292058944702148, AbsoluteBox(102, 97, 189, 240)),
                                                  DetectedObject(ObjectLabel::PERSON, 0.9285259246826172, AbsoluteBox(228, 224, 430, 308)),
                                                  DetectedObject(ObjectLabel::PERSON, 0.9241598844528198, AbsoluteBox(295, 10, 362, 189)),
                                                  DetectedObject(ObjectLabel::PERSON, 0.9140675067901611, AbsoluteBox(212, 12, 271, 182)),
                                                  DetectedObject(ObjectLabel::BED, 0.9001074433326721, AbsoluteBox(24, 150, 173, 303)),
                                                  DetectedObject(ObjectLabel::HUMAN_HEAD, 0.8848603963851929, AbsoluteBox(547, 113, 607, 194)),
                                                  DetectedObject(ObjectLabel::HUMAN_HEAD, 0.8480384349822998, AbsoluteBox(116, 97, 145, 133)),
                                                  DetectedObject(ObjectLabel::HUMAN_HEAD, 0.7748387455940247, AbsoluteBox(222, 13, 244, 43)),
                                                  DetectedObject(ObjectLabel::HUMAN_HEAD, 0.7738904356956482, AbsoluteBox(230, 228, 268, 259)),
                                                  DetectedObject(ObjectLabel::HUMAN_HEAD, 0.7353612780570984, AbsoluteBox(308, 10, 333, 41)),
                                                  DetectedObject(ObjectLabel::HUMAN_HEAD, 0.5477920174598694, AbsoluteBox(0, 212, 26, 269))
                                              });

  EXPECT_EQ(detections.size(), expected.size());
  for (auto i = 0; i < expected.size(); i++) {
    auto& actual = detections[i];
    auto& ref = expected[i];
    EXPECT_LT(std::abs(actual.confidence - ref.confidence), 0.001f);
    EXPECT_EQ(actual.label, ref.label);
    EXPECT_LE(AbsoluteBox::max_diff(actual.bbox, ref.bbox), 1);
  }
}
}