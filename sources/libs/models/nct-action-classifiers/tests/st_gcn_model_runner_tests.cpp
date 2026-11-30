#include <gtest/gtest.h>
#include <nct_action_classifiers/model_factory.hpp>
#include <nct_core/tests/assets.hpp>
#include "sequence_helpers.hpp"

namespace nct::ml::har {

class StGCNModelRunnerTests : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
};

TEST_F(StGCNModelRunnerTests, CheckOutputOnBatchedSequences) {
//  given:
  auto cuda_parameters = CUDAParameters(0);
  auto model_runner = ModelFactory::create(cuda_parameters);

  auto sequence_tensor = Tensor4D<float>(3, 3, 80, 18);
  sequence_tensor.load(path_resolver_.resolve("full_sequences_80_batch_3.bin"));

  auto sequences = std::vector<SkeletonSequence>({
                                                     to_skeleton_sequence(sequence_tensor[0]),
                                                     to_skeleton_sequence(sequence_tensor[1]),
                                                     to_skeleton_sequence(sequence_tensor[2])
                                                 });

  auto expected_result = std::vector<ActionScores>(
      {
          ActionScores(0.0086427f, 0.87103f, 0.0051784f, 0.111f, 0.0041542f),
          ActionScores(0.001761f, 0.0017662f, 0.0013307f, 0.99383f, 0.0013168f),
          ActionScores(0.061378f, 0.53705f, 0.014673f, 0.37606f, 0.010838f)
      });
// when:

  auto result = model_runner->run(to_sequence_references(sequences));

//then:

  for (auto i = 0; i < 3; i++) {
    EXPECT_TRUE(ActionScores::are_close(result[i], expected_result[i], 0.0005f));
  }
}
}