#include <gtest/gtest.h>
#include <nct_action_classifiers/preprocessing/sequence_normalizer.hpp>
#include <nct_core/tests/assets.hpp>
#include "../sequence_helpers.hpp"

namespace nct::ml::har {

class SequenceNormalizerTest : public ::testing::Test {
 protected:
  SequenceNormalizer normalizer;
  test::AssetPathResolver path_resolver_;

  Tensor3D<float> create_valid_output_tensor() {
    return Tensor3D<float>(2, 80, pose::Skeleton::length);
  }

  pose::Skeleton create_dummy_skeleton(const AbsolutePoint &point, float conf) {
    auto points = pose::Skeleton::SkeletonPoints();
    points.fill(pose::SkeletonPoint{point, conf});

    return pose::Skeleton(
        std::move(points)
    );
  }
};

using pose::Skeleton;
using pose::SkeletonPoint;

TEST_F(SequenceNormalizerTest, CheckInvalidTensorShapeThrows) {
  auto t1 = Tensor3D<float>(1, 80, 18); // Invalid first dimension (expected: 2)
  EXPECT_THROW(normalizer.normalize(SkeletonSequence(), t1), InvalidArgument);
  auto t2 = Tensor3D<float>(2, 85, 18);  // Invalid second dimension (expected: 80)
  EXPECT_THROW(normalizer.normalize(SkeletonSequence(), t2), InvalidArgument);
  auto t3 = Tensor3D<float>(2, 80, 20);  // Invalid third dimension (expected: 18)
  EXPECT_THROW(normalizer.normalize(SkeletonSequence(), t3), InvalidArgument);

  auto t4 = create_valid_output_tensor(); // Dimensions correct
  EXPECT_NO_THROW(normalizer.normalize(SkeletonSequence(), t4));
}

TEST_F(SequenceNormalizerTest, CheckEmptySequence) {
//  given:
  auto sequence = SkeletonSequence();
  auto output = create_valid_output_tensor();

//  when:
  normalizer.normalize(sequence, output);

//  then:
  auto empty_output = create_valid_output_tensor();
  empty_output.clear();

  EXPECT_EQ(output, empty_output);
}

TEST_F(SequenceNormalizerTest, CheckIfIgnoringSkeletonPointsWithZeroConfidence) {
//  given:
  auto sequence = SkeletonSequence();
  sequence.add_skeleton(create_dummy_skeleton(AbsolutePoint(100, 100), 0.f));
  sequence.add_skeleton(create_dummy_skeleton(AbsolutePoint(100, 100), 0.f));
  sequence.add_skeleton(create_dummy_skeleton(AbsolutePoint(100, 100), 0.f));
  auto output = create_valid_output_tensor();

//  when:
  normalizer.normalize(sequence, output);

//  then:
  auto empty_output = create_valid_output_tensor();
  empty_output.clear();

  EXPECT_EQ(output, empty_output);
}

TEST_F(SequenceNormalizerTest, CheckSignleSkeletonNormalization) {
//  given:
  auto sequence_tensor = Tensor3D<float>(3, 80, 18);
  sequence_tensor.load(path_resolver_.resolve("sequence_with_single_skeleton.bin"));

  auto sequence = to_skeleton_sequence(sequence_tensor);

  auto output_ref = create_valid_output_tensor();
  output_ref.load(path_resolver_.resolve("single_normalized_sequence.bin"));

  auto output = create_valid_output_tensor();
//  when:
  normalizer.normalize(sequence, output);

//  then:
  EXPECT_TRUE(Tensor3D<float>::is_content_similar(output, output_ref, 0.005f));
}

TEST_F(SequenceNormalizerTest, CheckSingleFuullSequenceNormalization) {
//  given:
  auto sequence_tensor = Tensor4D<float>(3, 3, 80, 18);
  sequence_tensor.load(path_resolver_.resolve("full_sequences_80_batch_3.bin"));

  auto sequence = to_skeleton_sequence(sequence_tensor[0]);

  auto output_ref = Tensor4D<float>(3, 2, 80, 18);
  output_ref.load(path_resolver_.resolve("full_sequences_batch_3_normalized.bin"));

  auto output = create_valid_output_tensor();

//  when:
  normalizer.normalize(sequence, output);

//  then:
  EXPECT_TRUE(Tensor3D<float>::is_content_similar(output, output_ref[0], 0.005f));
}

TEST_F(SequenceNormalizerTest, CheckBatchSequenceNormalization) {
//  given:
  auto sequence_tensor = Tensor4D<float>(3, 3, 80, 18);
  sequence_tensor.load(path_resolver_.resolve("full_sequences_80_batch_3.bin"));

  auto sequences = std::vector<SkeletonSequence>({
                                                     to_skeleton_sequence(sequence_tensor[0]),
                                                     to_skeleton_sequence(sequence_tensor[1]),
                                                     to_skeleton_sequence(sequence_tensor[2])
                                                 });

  auto output_ref = Tensor4D<float>(3, 2, 80, 18);
  output_ref.load(path_resolver_.resolve("full_sequences_batch_3_normalized.bin"));

  auto output = Tensor4D<float>(3, 2, 80, 18);

//  when:
  normalizer.normalize(to_sequence_references(sequences), output);

//  then:
  EXPECT_TRUE(Tensor3D<float>::is_content_similar(output, output_ref, 0.005f));
}
}