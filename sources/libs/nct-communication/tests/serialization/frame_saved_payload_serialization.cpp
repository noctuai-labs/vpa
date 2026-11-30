#include <gtest/gtest.h>
#include <nct_communication/new_frame_saved.hpp>

#include "../timestamp.hpp"

#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::communication {

class FrameSavedPayloadSerializationTest : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
  NewFrameSavedSerializer serializer_;
};

TEST_F(FrameSavedPayloadSerializationTest, CheckSerialization) {
  //  given:
  const auto json_content = Filesystem::read_string(path_resolver_.resolve("frame_saved/sample.json"));
  const auto expected =
      NewFrameSaved{"SampleStream", SAMPLE_TIMESTAMP, "SampleStream/frame.jpeg", "SampleStream/metadata.json"};
  //  when:
  auto serialized = serializer_.to_json_string(expected);
  auto deserialized = serializer_.from_json_string(json_content);

  //  then:
  EXPECT_EQ(expected, deserialized);
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

}