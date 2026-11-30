#include <gtest/gtest.h>
#include <nct_core/batch.hpp>

namespace nct {

TEST(BatchResolverTest, CheckValidStreams) {
//  given:
  std::vector<StreamID> stream_ids = {1, 2, 3};
//  then:
  auto batched_result = compose_batch(std::vector<int>{100, 200, 300}, stream_ids);

//  then:
  EXPECT_EQ(batched_result.size(), 3);
  EXPECT_EQ(batched_result[1], 100);
  EXPECT_EQ(batched_result[2], 200);
  EXPECT_EQ(batched_result[3], 300);
}

TEST(BatchResolverTest, CheckStreamResultNotOverriden) {
//  given:
  std::vector<StreamID> stream_ids = {1, 2, 3, 4, 1};

//  when:
  auto batched_result = compose_batch(std::vector<int>{9, 9, 9, 9, 100}, stream_ids);

//  then:
  EXPECT_EQ(batched_result.size(), 4);
  EXPECT_EQ(batched_result[1], 9);
  EXPECT_EQ(batched_result[2], 9);
  EXPECT_EQ(batched_result[3], 9);
  EXPECT_EQ(batched_result[4], 9);
}

TEST(BatchResolverTest, CheckInvalidSizeError) {
//  given:
  std::vector<StreamID> stream_ids = {1, 2, 4, 1};
  std::vector<int> results = {9, 9, 9, 9, 9};

//  then:
  EXPECT_THROW(compose_batch(std::vector<int>{9, 9, 9, 9, 9}, stream_ids), InvalidArgument);
}

}