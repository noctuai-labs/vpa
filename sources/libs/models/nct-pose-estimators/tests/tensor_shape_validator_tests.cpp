#include <gtest/gtest.h>
#include <nct_pose_estimators/trt_pose/postprocessing/tensor_shape_validator.hpp>

namespace nct::ml::pose {

class TensorShapeValidatorTests : public ::testing::Test {
 protected:
  TensorShapeValidator validator;
};

TEST_F(TensorShapeValidatorTests, CheckCMAP) {
  EXPECT_NO_THROW(
      validator.check_cmap(Tensor4D<float>(1, 18, 56, 56), 1);
      );

  EXPECT_NO_THROW(
      validator.check_cmap(Tensor4D<float>(2, 18, 56, 56), 2);
  );

  EXPECT_NO_THROW(
      validator.check_cmap(Tensor4D<float>(2, 18, 56, 56), 1);
  );

  EXPECT_THROW(
      validator.check_cmap(Tensor4D<float>(2, 18, 56, 56), 3),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_cmap(Tensor4D<float>(1, 100, 56, 56), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_cmap(Tensor4D<float>(1, 18, 100, 56), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_cmap(Tensor4D<float>(1, 18, 56, 100), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckPAF) {
  EXPECT_NO_THROW(
      validator.check_paf(Tensor4D<float>(1, 42, 56, 56), 1);
  );

  EXPECT_NO_THROW(
      validator.check_paf(Tensor4D<float>(2, 42, 56, 56), 2);
  );

  EXPECT_NO_THROW(
      validator.check_paf(Tensor4D<float>(2, 42, 56, 56), 1);
  );

  EXPECT_THROW(
      validator.check_paf(Tensor4D<float>(2, 42, 56, 56), 3),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_paf(Tensor4D<float>(1, 100, 56, 56), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_paf(Tensor4D<float>(1, 42, 100, 56), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_paf(Tensor4D<float>(1, 42, 56, 100), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckPeaks) {
  EXPECT_NO_THROW(
      validator.check_peaks(Tensor4D<int>(1, 18, 100, 2), 1);
  );

  EXPECT_NO_THROW(
      validator.check_peaks(Tensor4D<int>(2, 18, 100, 2), 2);
  );

  EXPECT_NO_THROW(
      validator.check_peaks(Tensor4D<int>(2, 18, 100, 2), 1);
  );

  EXPECT_THROW(
      validator.check_peaks(Tensor4D<int>(2, 18, 100, 2), 3),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_peaks(Tensor4D<int>(1, 100, 100, 2), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_peaks(Tensor4D<int>(1, 18, 150, 2), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_peaks(Tensor4D<int>(1, 18, 100, 20), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckNormalizedPeaks) {
  EXPECT_NO_THROW(
      validator.check_normalized_peaks(Tensor4D<float>(1, 18, 100, 2), 1);
  );

  EXPECT_NO_THROW(
      validator.check_normalized_peaks(Tensor4D<float>(2, 18, 100, 2), 2);
  );

  EXPECT_NO_THROW(
      validator.check_normalized_peaks(Tensor4D<float>(2, 18, 100, 2), 1);
  );

  EXPECT_THROW(
      validator.check_normalized_peaks(Tensor4D<float>(2, 18, 100, 2), 3),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_normalized_peaks(Tensor4D<float>(1, 100, 100, 2), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_normalized_peaks(Tensor4D<float>(1, 18, 150, 2), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_normalized_peaks(Tensor4D<float>(1, 18, 100, 20), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckPeakConfidences) {
  EXPECT_NO_THROW(
      validator.check_peak_confidences(Tensor3D<float>(1, 18, 100), 1);
  );

  EXPECT_NO_THROW(
      validator.check_peak_confidences(Tensor3D<float>(2, 18, 100), 2);
  );

  EXPECT_NO_THROW(
      validator.check_peak_confidences(Tensor3D<float>(2, 18, 100), 1);
  );

  EXPECT_THROW(
      validator.check_peak_confidences(Tensor3D<float>(2, 18, 100), 3),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_peak_confidences(Tensor3D<float>(1, 100, 100), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_peak_confidences(Tensor3D<float>(1, 18, 150), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckScoreGraph) {
  EXPECT_NO_THROW(
      validator.check_score_graph(Tensor4D<float>(1, 21, 100, 100), 1);
  );

  EXPECT_NO_THROW(
      validator.check_score_graph(Tensor4D<float>(2,  21, 100, 100), 2);
  );

  EXPECT_NO_THROW(
      validator.check_score_graph(Tensor4D<float>(2,  21, 100, 100), 1);
  );

  EXPECT_THROW(
      validator.check_score_graph(Tensor4D<float>(2,  21, 100, 100), 3),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_score_graph(Tensor4D<float>(1,  100, 100, 100), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_score_graph(Tensor4D<float>(1,  21, 150, 100), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_score_graph(Tensor4D<float>(1,  21, 100, 150), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckConnections) {
  EXPECT_NO_THROW(
      validator.check_connections(Tensor4D<int>(1, 21, 2, 100), 1);
  );

  EXPECT_NO_THROW(
      validator.check_connections(Tensor4D<int>(2, 21, 2, 100), 2);
  );

  EXPECT_NO_THROW(
      validator.check_connections(Tensor4D<int>(2, 21, 2, 100), 1);
  );

  EXPECT_THROW(
      validator.check_connections(Tensor4D<int>(2, 21, 2, 100), 3),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_connections(Tensor4D<int>(1, 100, 2, 100), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_connections(Tensor4D<int>(1, 21, 20, 100), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_connections(Tensor4D<int>(1, 21, 2, 150), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckObjects) {
  EXPECT_NO_THROW(
      validator.check_objects(Tensor3D<int>(1, 100, 18), 1);
  );

  EXPECT_NO_THROW(
      validator.check_objects(Tensor3D<int>(2, 100, 18), 2);
  );

  EXPECT_NO_THROW(
      validator.check_objects(Tensor3D<int>(2, 100, 18), 1);
  );

  EXPECT_THROW(
      validator.check_objects(Tensor3D<int>(2, 100, 18), 3),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_objects(Tensor3D<int>(1, 150, 18), 1),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_objects(Tensor3D<int>(1, 100, 150), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckCounts) {
  EXPECT_NO_THROW(
      validator.check_counts(Tensor2D<int>(1, 18), 1);
  );

  EXPECT_NO_THROW(
      validator.check_counts(Tensor2D<int>(2, 18), 2);
  );

  EXPECT_NO_THROW(
      validator.check_counts(Tensor2D<int>(2, 18), 1);
  );

  EXPECT_THROW(
      validator.check_counts(Tensor2D<int>(1, 18), 2),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_counts(Tensor2D<int>(1, 100), 1),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckObjectCounts) {
  EXPECT_NO_THROW(
      validator.check_object_counts(Tensor1D<int>(1), 1);
  );

  EXPECT_NO_THROW(
      validator.check_object_counts(Tensor1D<int>(2), 2);
  );

  EXPECT_NO_THROW(
      validator.check_object_counts(Tensor1D<int>(3), 2);
  );

  EXPECT_THROW(
      validator.check_object_counts(Tensor1D<int>(2), 3),
      InvalidTensorShape
  );
}

TEST_F(TensorShapeValidatorTests, CheckTopology) {
  EXPECT_NO_THROW(
      validator.check_topology(Tensor2D<int>(21, 4));
  );

  EXPECT_THROW(
      validator.check_topology(Tensor2D<int>(100, 4)),
      InvalidTensorShape
  );

  EXPECT_THROW(
      validator.check_topology(Tensor2D<int>(21, 100)),
      InvalidTensorShape
  );
}
}