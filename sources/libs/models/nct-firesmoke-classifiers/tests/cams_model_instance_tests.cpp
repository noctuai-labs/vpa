#include <gtest/gtest.h>
#include <nct_core/tests/assets.hpp>
#include <nct_firesmoke_classifers/model_factories.hpp>

namespace nct::ml::firesmoke {
using nct::test::AssetPathResolver;

class CAMSModelInstanceTests : public ::testing::Test {
 protected:
  AssetPathResolver path_resolver_;
  CUDAParameters cuda_parameters_ = CUDAParameters(0);
};

TEST_F(CAMSModelInstanceTests, CheckCAMValuesExpected) {
//  given:
  auto model_instance = CAMClassifierFactory::create_model_instance(cuda_parameters_, Variant::Tunnel);
  auto input = Tensor4D<float>(1, 240, 240, 3);
  auto smoke_cam_ref = Tensor3D<float>(1,8,8);
  auto fire_cam_ref = Tensor3D<float>(1,8,8);

  input.load(path_resolver_.resolve("tunnels/sample_tensors/5105_input.bin"));
  smoke_cam_ref.load(path_resolver_.resolve("tunnels/sample_tensors/5105_smoke_map.bin"));
  fire_cam_ref.load(path_resolver_.resolve("tunnels/sample_tensors/5105_fire_map.bin"));

  auto smoke_cam = Tensor3D<float>(1,8,8);
  auto fire_cam = Tensor3D<float>(1,8,8);
  auto fire_prob = Tensor2D<float>(1,1);
  auto smoke_prob = Tensor2D<float>(1,1);

  auto model_io_buffers = DefaultModelIOBuffers(TensorRefVector{input, smoke_cam, smoke_prob, fire_cam, fire_prob});
//  when:
  input.to_gpu();
  model_instance->run(model_io_buffers, 1);

// then:
  fire_cam.to_cpu();
  smoke_cam.to_cpu();

  EXPECT_TRUE(Tensor3D<float>::is_content_similar(smoke_cam_ref, smoke_cam, 0.005f));
  EXPECT_TRUE(Tensor3D<float>::is_content_similar(fire_cam_ref, fire_cam, 0.005f));
}

}