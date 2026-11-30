#include <nct_core/plugin/buffer_processing_policy.hpp>
#include <gtest/gtest.h>

namespace nct {

class TestSequenceBufferProcessingPolicy : public ::testing::TestWithParam<std::pair<int, std::vector<bool>>> {};

TEST_P(TestSequenceBufferProcessingPolicy, CheckIfFrameSkippingWorks) {
  auto params = GetParam();
  auto processing_interval = std::get<0>(params);
  auto expected_results = std::get<1>(params);
  auto policy = SequenceBufferProcessingPolicy(processing_interval);

  for (auto expected_result : expected_results) {
    policy.next(datetime::now());
    ASSERT_EQ(policy.should_process_current_buffer(), expected_result);
  }
}

INSTANTIATE_TEST_SUITE_P(
    TestSequenceBufferProcessingPolicy,
    TestSequenceBufferProcessingPolicy,
    ::testing::Values(std::make_pair(0, std::vector<bool>({true, true, true, true, true, true, true, true, true, true })),
                      std::make_pair(1, std::vector<bool>({true, true, true, true, true, true, true, true, true, true })),
                      std::make_pair(2, std::vector<bool>({false, true, false, true, false, true, false, true, false, true })),
                      std::make_pair(3, std::vector<bool>({false, false, true, false, false, true })),
                      std::make_pair(10, std::vector<bool>({false, false, false, false, false, false, false, false, false, true }))
    )

    );
}