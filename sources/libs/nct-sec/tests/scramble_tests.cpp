#include <gtest/gtest.h>
#include <nct_sec/blob_scrambler.hpp>

namespace nct::sec {

struct TestData {
  BlobScrambler::Order order;
  Blob blob;
};

class BinaryScramblingTest : public testing::Test{};

class BinaryScramblingTestMissingChunks : public testing::TestWithParam<TestData> {};

class BinaryScramblingTestSizeMismatch : public testing::TestWithParam<TestData> {};

struct ScrambledTestData {
  BlobScrambler::Order order;
  Blob plain;
  Blob scrambled;
};

class BinaryScramblingTestScrambling : public testing::TestWithParam<ScrambledTestData> {};

TEST_F(BinaryScramblingTest, CheckThrowsOnEmptyOrder) {
  auto empty_order = BlobScrambler::Order();
  auto test_blob = Blob();

  EXPECT_THROW(auto blob = BlobScrambler::scramble(test_blob, empty_order), EmptyOrderError);
  EXPECT_THROW(auto blob = BlobScrambler::descramble(test_blob, empty_order), EmptyOrderError);
}




TEST_P(BinaryScramblingTestMissingChunks, CheckThrowsOnMissingChunksInOrder) {
  auto params = GetParam();
  auto &order = params.order;
  auto &test_blob = params.blob;

  EXPECT_THROW(auto blob = BlobScrambler::scramble(test_blob, order), MissingChunksError);
  EXPECT_THROW(auto blob = BlobScrambler::descramble(test_blob, order), MissingChunksError);
}

INSTANTIATE_TEST_SUITE_P(BinaryScramblingTestMissingChunks,
                         BinaryScramblingTestMissingChunks,
                         ::testing::Values(
                             TestData{
                                 {1, 2, 3}
                             },
                             TestData{
                                 {0, 2, 3}
                             },
                             TestData{
                                 {0, 1, 2, 3, 100}
                             }
                         )
);

TEST_P(BinaryScramblingTestSizeMismatch, CheckThrowsOnNonCompatibleSize) {
  auto params = GetParam();
  auto &order = params.order;
  auto &test_blob = params.blob;

  EXPECT_THROW(auto blob = BlobScrambler::scramble(test_blob, order), InvalidChunkSize);
  EXPECT_THROW(auto blob = BlobScrambler::descramble(test_blob, order), InvalidChunkSize);
}

INSTANTIATE_TEST_SUITE_P(BinaryScramblingTestSizeMismatch,
                         BinaryScramblingTestSizeMismatch,
                         ::testing::Values(
                             TestData{
                                 {1, 0, 2, 3},
                                 Blob(3)
                             },
                             TestData{
                               {1, 0, 3, 2},
                               Blob(5)
                             },
                             TestData{
                                 {1, 0, 3, 2},
                                 Blob(61)
                             }
                         )
);

TEST_P(BinaryScramblingTestScrambling, CheckScramblingDescramblingOutput) {
  auto params = GetParam();

  auto scrambled = BlobScrambler::scramble(params.plain, params.order);
  EXPECT_EQ(scrambled, params.scrambled);

  auto descrambled = BlobScrambler::descramble(params.scrambled, params.order);
  EXPECT_EQ(descrambled, params.plain);
}

INSTANTIATE_TEST_SUITE_P(BinaryScramblingTestScrambling,
                         BinaryScramblingTestScrambling,
                         ::testing::Values(
                             ScrambledTestData{
                                 {0, 1, 2, 3},
                                 BlobHelper::to_blob("ABCD"),
                                 BlobHelper::to_blob("ABCD"),
                             },
                             ScrambledTestData{
                                 {0, 1, 2, 3},
                                 BlobHelper::to_blob("ABCDEFGH"),
                                 BlobHelper::to_blob("ABCDEFGH"),
                             },
                             ScrambledTestData{
                                 {0, 1},
                                 BlobHelper::to_blob("ABCDEFGH"),
                                 BlobHelper::to_blob("ABCDEFGH"),
                             },
                             ScrambledTestData{
                                 {0},
                                 BlobHelper::to_blob("ABCDEFGH"),
                                 BlobHelper::to_blob("ABCDEFGH"),
                             },
                             ScrambledTestData{
                                 {1, 0},
                                 BlobHelper::to_blob("ABCDEFGH"),
                                 BlobHelper::to_blob("EFGHABCD")
                             },
                             ScrambledTestData{
                                 {2, 0, 1, 3},
                                 BlobHelper::to_blob("ABCDEFGH"),
                                 BlobHelper::to_blob("EFABCDGH")
                             },
                             ScrambledTestData{
                                 {7, 5, 6, 4, 2, 0, 1, 3},
                                 BlobHelper::to_blob("ABCDEFGH"),
                                 BlobHelper::to_blob("HFGECABD")
                             },
                             ScrambledTestData{
                                 {2, 0, 3, 1},
                                 BlobHelper::to_blob("000/111/222/333/"),
                                 BlobHelper::to_blob("222/000/333/111/")
                             }
                         )
);
}

