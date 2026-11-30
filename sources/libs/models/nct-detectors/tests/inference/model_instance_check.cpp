#include <nct_detectors/model_runner_factory.hpp>
#include <nct_core/tests/assets.hpp>
#include "gtest/gtest.h"

namespace nct::ml {

class YoloXmodelInstanceCheck : public ::testing::Test {
 public:
  test::AssetPathResolver path_resolver_;
};

TEST_F(YoloXmodelInstanceCheck, CheckOutput) {
//  given:
  auto cuda_params = CUDAParameters(0);
  auto
      model_instance = DetectorModelRunnerFactory::create_model_instance(cuda_params, "BedExit");

  constexpr int model_boxes_no = 4389;
  auto input_ref = Tensor4D<float>(1, 352, 608, 3);
  input_ref.load(path_resolver_.resolve("healthcare_bin/images.bin"));

  auto boxes_ref = Tensor3D<float>(1, model_boxes_no, 4);
  boxes_ref.load(path_resolver_.resolve("healthcare_bin/boxes.bin"));

  auto classes_ref = Tensor1D<int>(model_boxes_no);
  classes_ref.load(path_resolver_.resolve("healthcare_bin/classes.bin"));

  auto scores_ref = Tensor1D<float>(model_boxes_no);
  scores_ref.load(path_resolver_.resolve("healthcare_bin/scores.bin"));

  auto boxes = Tensor3D<float>(1, model_boxes_no, 4);
  auto classes = Tensor1D<int>(model_boxes_no);
  auto scores = Tensor1D<float>(model_boxes_no);

  auto model_io_buffers = DefaultModelIOBuffers(
      TensorRefVector{input_ref, scores, classes, boxes}
  );


// when:
  input_ref.to_gpu();
  model_instance->run(model_io_buffers, 1);
  boxes.to_cpu();
  scores.to_cpu();
  classes.to_cpu();


//  then:
  EXPECT_LT(Tensor1D<float>::get_max_diff(boxes, boxes_ref), 2.f);
  EXPECT_LT(Tensor1D<float>::get_max_diff(scores, scores_ref), .03f);

  for (auto i = 0; i < model_boxes_no; i++) {
    if (scores_ref[i] > 0.05f) {
      EXPECT_EQ(classes[i], classes_ref[i]);
    }
  }
}
}
