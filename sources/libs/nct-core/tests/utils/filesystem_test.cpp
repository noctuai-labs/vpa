#include <gtest/gtest.h>

#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct {

class FilesystemTests : public testing::Test {
 public:
  test::AssetPathResolver path_resolver_;
};

TEST_F(FilesystemTests, CheckReadBinary) {
  auto path = path_resolver_.resolve("filesystem/bytes.bin");

  auto content = Filesystem::read_binary(path);

  Blob expected = {0x02, 0x03, 0x05, 0x07};
  EXPECT_EQ(content, expected);
}
}