#include <gtest/gtest.h>

#include <nct_core/utils/filesystem.hpp>

namespace nct {

struct PathJoinTestParams {
  std::string first;
  std::string second;
  std::string expected;
};

class FilesystemPathJoinTests : public testing::TestWithParam<PathJoinTestParams> {

};

TEST_P(FilesystemPathJoinTests, CheckPathJoins) {
// Given:
  const auto &params = GetParam();
// When:
  auto joined = Filesystem::path_join(params.first, params.second);
// Then:
  EXPECT_EQ(joined, params.expected);
}

INSTANTIATE_TEST_SUITE_P(
    FilesystemPathTests,
    FilesystemPathJoinTests,
    ::testing::Values(
        PathJoinTestParams {
          "/tmp",
          "f1.txt",
          "/tmp/f1.txt"
        },
        PathJoinTestParams {
            "/tmp",
            "next_dir",
            "/tmp/next_dir"
        },
        PathJoinTestParams {
            "/tmp",
            "dir with space",
            "/tmp/dir with space"
        },
        PathJoinTestParams {
            "/tmp/",
            "/dir with space",
            "/dir with space"
        },
        PathJoinTestParams {
            "/tmp/",
            "/another/absolute",
            "/another/absolute"
        },
        PathJoinTestParams {
            "",
            "/dir with space",
            "/dir with space"
        },
        PathJoinTestParams {
            "",
            "",
            ""
        },
        PathJoinTestParams {
            "relative",
            "subdir",
            "relative/subdir"
        },
        PathJoinTestParams {
            "./relative",
            "subdir",
            "relative/subdir"
        },
        PathJoinTestParams {
            "./relative",
            "subdir/subdir2",
            "relative/subdir/subdir2"
        },
        PathJoinTestParams {
            "./relative",
            "subdir///subdir2",
            "relative/subdir/subdir2"
        }
    ));
}