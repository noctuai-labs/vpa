#include <gtest/gtest.h>
#include <nct_core/tests/assets.hpp>
#include <nct_action_classifiers/model_factory.hpp>

namespace nct::ml::har {

class StGcnModelInstanceTests : public ::testing::Test {
 public:
  nct::test::AssetPathResolver path_resolver_;
};

TEST_F(StGcnModelInstanceTests, CheckModelInstanceLoads) {
//  given:
  auto cuda_parameters = nct::CUDAParameters(0);
//  then:
  EXPECT_NO_THROW(
      auto model_instance = ModelFactory::create_model_instance(cuda_parameters);
  );
}

TEST_F(StGcnModelInstanceTests, CheckModelOutput) {
//  given:
  auto cuda_parameters = nct::CUDAParameters(0);
  auto model_instance = ModelFactory::create_model_instance(cuda_parameters);

  auto input_tensor = Tensor4D<float>(3, 2, 80, 18);
  input_tensor.load(path_resolver_.resolve("input_stgcn.bin"));
  auto output_tensor_ref = Tensor2D<float>(3,5);
  output_tensor_ref.load(path_resolver_.resolve("output_stgcn.bin"));

  auto output_tensor = Tensor2D<float>(3,5);
  auto model_io_buffers = DefaultModelIOBuffers({input_tensor, output_tensor});

//  when:
  input_tensor.to_gpu();
  model_instance->run(model_io_buffers, 3);
  output_tensor.to_cpu();

//  then:
  EXPECT_LE(Tensor2D<float>::get_max_diff(output_tensor, output_tensor_ref), 0.015f);
}
}