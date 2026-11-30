#include <gtest/gtest.h>

#include "nct_communication/poison_pill.hpp"

#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::communication {

struct PoisonPillSerializerTestData {
  std::string json_path;
  PoisonPill expected;
};

class PoisonPillSerializerTest : public ::testing::TestWithParam<PoisonPillSerializerTestData> {
 protected:
  test::AssetPathResolver path_resolver_;
  PoisonPillSerializer serializer_;
};

namespace {
const std::string APP_ID = "aecdd78a-2873-11ed-a261-0242ac120002";
}

TEST_P(PoisonPillSerializerTest, CheckSerializeDeserializer) {
  //  given:
  const auto& params = GetParam();
  auto json_content = Filesystem::read_string(path_resolver_.resolve(params.json_path));

  const auto& expected = params.expected;

  //  when:
  auto serialized = serializer_.to_json_string(expected);
  auto deserialized = serializer_.from_json_string(json_content);

  //  then:
  EXPECT_EQ(expected, deserialized);
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

INSTANTIATE_TEST_SUITE_P(PoisonPillSerializerTest, PoisonPillSerializerTest,
                         testing::Values(PoisonPillSerializerTestData{"poison_pill/sample.json", PoisonPill{APP_ID}}));
}