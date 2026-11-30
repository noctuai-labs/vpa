#include <gtest/gtest.h>

#include <nct_pose_estimators/model_factory.hpp>
#include <nct_core/tests/assets.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/ml/tensor.hpp>

namespace nct::ml::pose {
class TRTPOSEModelRunnerTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

void check_skeletons(const Skeletons& skeletons, const Tensor3D<float> ref) {
  auto idx = 0;

  for (const auto& skeleton : skeletons) {
    auto keypoint_idx = 0;
    for (auto keypoint : skeleton.points) {
      EXPECT_TRUE(std::abs(keypoint.score - ref[idx][keypoint_idx][2]) < 0.1f);
      keypoint_idx++;
    }
    idx++;
  }
};

TEST_F(TRTPOSEModelRunnerTests, CheckModelInstanceReproducesPythonResult) {
//  given:
  Tensor4D<float> input(1, 3, 224, 224);
  Tensor4D<float> cmap(1, 18, 56, 56);
  Tensor4D<float> paf(1, 42, 56, 56);

  Tensor4D<float> paf_ref(1, 42, 56, 56);
  Tensor4D<float> cmap_ref(1, 18, 56, 56);

  input.load(path_resolver_.resolve("model_input_0_255.bin"));
  paf_ref.load(path_resolver_.resolve("paf.bin"));
  cmap_ref.load(path_resolver_.resolve("cmap.bin"));

  input.to_gpu();

  auto cuda_parameters = CUDAParameters(0);
  auto model_instance = ModelFactory::create_model_instance(cuda_parameters);
  auto model_io_buffers = DefaultModelIOBuffers(TensorRefVector({input, cmap, paf}));

  model_instance->run(model_io_buffers, 1);

  paf.to_cpu();
  cmap.to_cpu();

  EXPECT_TRUE(ATensor<float>::is_content_similar(paf, paf_ref, 0.01f));
  EXPECT_TRUE(ATensor<float>::is_content_similar(cmap, cmap_ref, 0.01f));
}

TEST_F(TRTPOSEModelRunnerTests, SingleMosaic) {
//  given:
  using nct::frames::opencv::BatchedFrames;
  using nct::frames::opencv::Frame;
  auto cuda_parameters = CUDAParameters(0);
  auto model_runner_ = ModelFactory::create(cuda_parameters);

  auto mosaics = BatchedFrames(
      {
          Frame(path_resolver_.resolve("mosaic.jpeg"),"mosaic")
      }
  );

//  when:
  auto skeletons = model_runner_->estimate(mosaics);

//  then:
  ASSERT_EQ(skeletons.size(), 1);
  EXPECT_EQ(skeletons[0].size(), 3);
}
}