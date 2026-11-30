#include <gtest/gtest.h>
#include "nct_communication/stream_status.hpp"

#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::communication {

struct StreamStatusSerializerTestData {
  std::string json_path;
  StreamStatus expected;
};

class StreamStatusSerializerTest : public ::testing::TestWithParam<StreamStatusSerializerTestData> {
 protected:
  test::AssetPathResolver path_resolver_;
  StreamStatusSerializer serializer_;
};

namespace {
const std::string APP_ID = "aecdd78a-2873-11ed-a261-0242ac120002";
const std::string STREAM_ID = "6d8a1351-250e-442f-bc13-0d1fe33a595b";
}

TEST_P(StreamStatusSerializerTest, CheckSerializeDeserializer) {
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

INSTANTIATE_TEST_SUITE_P(
    StreamStatusSerializerTest, StreamStatusSerializerTest,
    testing::Values(StreamStatusSerializerTestData{"stream_status/connecting.json",
                                                   StreamStatus{STREAM_ID, APP_ID, StreamState::CONNECTING}},
                    StreamStatusSerializerTestData{"stream_status/connected.json",
                                                   StreamStatus{STREAM_ID, APP_ID, StreamState::CONNECTED}},
                    StreamStatusSerializerTestData{"stream_status/removed.json",
                                                   StreamStatus{STREAM_ID, APP_ID, StreamState::REMOVED}}));
}