#include <nct_core/ml/chunked_batch_runner.hpp>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

namespace nct::ml {

using ::testing::_;

struct MockSettings {
  int val;
};

class BatchedFramesMock : public frames::IBatchedFrames {
 public:
  explicit BatchedFramesMock(size_t size) : size_(size) {}
  MOCK_METHOD(std::vector<frames::buffer::Description>, get_buffer_descriptions, (), (const));
  MOCK_METHOD(void, add_frame, (const frames::AFrame &), ());
  MOCK_METHOD(void, save_to_files, (const std::string &, const int), (const));
  MOCK_METHOD(std::unique_ptr<frames::IBatchedFrames>, clone, (), (const));
  MOCK_METHOD(void, get_chunk_, (int, int), ());

  MOCK_METHOD(frames::AFrame &, op, (int), (const));
  const frames::AFrame &operator[](int index) const override { return op(index); }
  frames::AFrame &operator[](int index) override { return op(index); }
  const frames::AFrame &operator[](const StreamUUID &uuid) const override { throw NotImplementedError(); }
  frames::AFrame &operator[](const StreamUUID &uuid) override { throw NotImplementedError(); }

  size_t get_frame_count() const override { return size_; }

  std::unique_ptr<frames::IBatchedFrames> get_chunk(int id1, int id2) const override {
    return std::make_unique<BatchedFramesMock>(id2 - id1);
  }

 private:
  size_t size_;
};

class ModelInstanceMock : public IModelInstance {
 public:
  explicit ModelInstanceMock(int max_b_size)
      : IModelInstance(settings::Model("name", "path", "3", "input", Resolution(1, 1), settings::ModelPrecision::FP16,
                                       {{"input", settings::TensorShape({max_b_size})}})) {}

  MOCK_METHOD(void, run, (IModelIOBuffers &, int), ());
};

class InferenceHelperMock : public IInferenceHelper<int, MockSettings> {
 public:
  MOCK_METHOD(void, pre_inference, (const frames::IBatchedFrames &), ());
  MOCK_METHOD(void, post_inference_, (const ChunkedIndices &, const std::vector<MockSettings> &), ());

  std::vector<int> post_inference(const ChunkedIndices &indices, const std::vector<MockSettings> &settings) override {
    post_inference_(indices, settings);
    std::vector<int> result;

    for (int i = 0; i < indices.get_batch_size(); i++) {
      result.push_back(counter++);
    }
    return result;
  }

 private:
  int counter = 0;
};

class ModelIOBuffersMock : public IModelIOBuffers {
 public:
  MOCK_METHOD(std::vector<void *>, gpu_buffers, (), (const));
};

class ChunkedBatchRunnerTests : public testing::Test {};

TEST_F(ChunkedBatchRunnerTests, RunOnEmpty) {
  const auto MAX_BATCH_SIZE = 5;
  const auto BATCH_SIZE = 0;
  auto model_instance = ModelInstanceMock(MAX_BATCH_SIZE);
  auto frames = BatchedFramesMock(BATCH_SIZE);
  auto model_io_buffers = ModelIOBuffersMock();
  auto settings = std::vector<MockSettings>(BATCH_SIZE);

  auto inference_helper = std::make_shared<InferenceHelperMock>();

  auto chunked_batch_runner = ChunkedBatchRunner<int, MockSettings>(inference_helper);

  EXPECT_CALL(model_instance, run).Times(0);
  EXPECT_CALL(*inference_helper, pre_inference).Times(0);
  EXPECT_CALL(*inference_helper, post_inference_).Times(0);

  auto result = chunked_batch_runner.run(model_instance, model_io_buffers, frames, settings);

  EXPECT_TRUE(result.empty());
}

TEST_F(ChunkedBatchRunnerTests, CheckInferenceWithinMaxBatchSize) {
  const auto MAX_BATCH_SIZE = 5;
  const auto BATCH_SIZE = 2;
  auto model_instance = ModelInstanceMock(MAX_BATCH_SIZE);
  auto frames = BatchedFramesMock(BATCH_SIZE);
  auto model_io_buffers = ModelIOBuffersMock();
  auto settings = std::vector<MockSettings>(BATCH_SIZE);

  auto inference_helper = std::make_shared<InferenceHelperMock>();

  auto chunked_batch_runner = ChunkedBatchRunner<int, MockSettings>(inference_helper);

  EXPECT_CALL(model_instance, run).Times(1);
  EXPECT_CALL(*inference_helper, pre_inference).Times(1);
  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{0, 2}, _));

  auto result = chunked_batch_runner.run(model_instance, model_io_buffers, frames, settings);

  EXPECT_EQ(result.size(), BATCH_SIZE);
  EXPECT_EQ(result, std::vector<int>({0, 1}));
}

TEST_F(ChunkedBatchRunnerTests, CheckInferenceExactMaxBatchSize) {
  const auto MAX_BATCH_SIZE = 5;
  const auto BATCH_SIZE = 5;
  auto model_instance = ModelInstanceMock(MAX_BATCH_SIZE);
  auto frames = BatchedFramesMock(BATCH_SIZE);
  auto model_io_buffers = ModelIOBuffersMock();
  auto settings = std::vector<MockSettings>(BATCH_SIZE);

  auto inference_helper = std::make_shared<InferenceHelperMock>();

  auto chunked_batch_runner = ChunkedBatchRunner<int, MockSettings>(inference_helper);

  EXPECT_CALL(model_instance, run).Times(1);
  EXPECT_CALL(*inference_helper, pre_inference).Times(1);
  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{0, 5}, _));

  auto result = chunked_batch_runner.run(model_instance, model_io_buffers, frames, settings);

  EXPECT_EQ(result.size(), BATCH_SIZE);
  EXPECT_EQ(result, std::vector<int>({0, 1, 2, 3, 4}));
}

TEST_F(ChunkedBatchRunnerTests, CheckInferenceOverMaxBatchSize) {
  const auto MAX_BATCH_SIZE = 5;
  const auto BATCH_SIZE = 7;
  auto model_instance = ModelInstanceMock(MAX_BATCH_SIZE);
  auto frames = BatchedFramesMock(BATCH_SIZE);
  auto model_io_buffers = ModelIOBuffersMock();
  auto settings = std::vector<MockSettings>(BATCH_SIZE);

  auto inference_helper = std::make_shared<InferenceHelperMock>();

  auto chunked_batch_runner = ChunkedBatchRunner<int, MockSettings>(inference_helper);

  EXPECT_CALL(model_instance, run).Times(2);
  EXPECT_CALL(*inference_helper, pre_inference).Times(2);

  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{0, 5}, _)).Times(1);
  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{5, 7}, _)).Times(1);

  auto result = chunked_batch_runner.run(model_instance, model_io_buffers, frames, settings);

  EXPECT_EQ(result.size(), BATCH_SIZE);
  EXPECT_EQ(result, std::vector<int>({0, 1, 2, 3, 4, 5, 6}));
}

TEST_F(ChunkedBatchRunnerTests, CheckInferenceExact2TimesMaxBatchSize) {
  const auto MAX_BATCH_SIZE = 5;
  const auto BATCH_SIZE = 10;
  auto model_instance = ModelInstanceMock(MAX_BATCH_SIZE);
  auto frames = BatchedFramesMock(BATCH_SIZE);
  auto model_io_buffers = ModelIOBuffersMock();
  auto settings = std::vector<MockSettings>(BATCH_SIZE);

  auto inference_helper = std::make_shared<InferenceHelperMock>();

  auto chunked_batch_runner = ChunkedBatchRunner<int, MockSettings>(inference_helper);

  EXPECT_CALL(model_instance, run).Times(2);
  EXPECT_CALL(*inference_helper, pre_inference).Times(2);

  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{0, 5}, _)).Times(1);
  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{5, 10}, _)).Times(1);

  auto result = chunked_batch_runner.run(model_instance, model_io_buffers, frames, settings);

  EXPECT_EQ(result.size(), BATCH_SIZE);
  EXPECT_EQ(result, std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9}));
}

TEST_F(ChunkedBatchRunnerTests, CheckInferenceCallThreeTimes) {
  const auto MAX_BATCH_SIZE = 5;
  const auto BATCH_SIZE = 12;
  auto model_instance = ModelInstanceMock(MAX_BATCH_SIZE);
  auto frames = BatchedFramesMock(BATCH_SIZE);
  auto model_io_buffers = ModelIOBuffersMock();
  auto settings = std::vector<MockSettings>(BATCH_SIZE);

  auto inference_helper = std::make_shared<InferenceHelperMock>();

  auto chunked_batch_runner = ChunkedBatchRunner<int, MockSettings>(inference_helper);

  EXPECT_CALL(model_instance, run).Times(3);
  EXPECT_CALL(*inference_helper, pre_inference).Times(3);

  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{0, 5}, _)).Times(1);
  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{5, 10}, _)).Times(1);
  EXPECT_CALL(*inference_helper, post_inference_(ChunkedIndices{10, 12}, _)).Times(1);

  auto result = chunked_batch_runner.run(model_instance, model_io_buffers, frames, settings);

  EXPECT_EQ(result.size(), BATCH_SIZE);
  EXPECT_EQ(result, std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}));
}

}