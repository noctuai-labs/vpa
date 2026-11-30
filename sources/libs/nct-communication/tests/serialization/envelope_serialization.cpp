#include <gtest/gtest.h>
#include "../timestamp.hpp"

#include "nct_communication/message.hpp"

#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::communication {

struct SamplePayload {
  std::string value;

  bool operator==(const SamplePayload &rhs) const { return value == rhs.value; }
  bool operator!=(const SamplePayload &rhs) const { return !(rhs == *this); }
};

struct SamplePayloadSerializer : public Serializer<SamplePayload> {
 public:
  SamplePayload from_json(const nlohmann::json &json) const { return SamplePayload{json.at("value")}; }
  nlohmann::json to_json(const SamplePayload &object) const {
    auto json = nlohmann::json::object();
    json["value"] = object.value;
    return json;
  }
};

using SampleMessage = Message<SamplePayload>;
using SampleMessageSerializer = MessageSerializer<SamplePayload, SamplePayloadSerializer>;

class EnvelopeSerializerTest : public ::testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
  SampleMessageSerializer serializer_;
};

TEST_F(EnvelopeSerializerTest, CheckSerializeDeserializer) {
  //  given:
  auto json_content = Filesystem::read_string(path_resolver_.resolve("envelope/sample_payload.json"));

  auto expected = SampleMessage(SamplePayload{"Sample payload"}, SAMPLE_TIMESTAMP, "VPA");

  //  when:
  auto serialized = serializer_.to_json_string(expected);
  auto deserialized = serializer_.from_json_string(json_content);

  //  then:
  EXPECT_EQ(expected, deserialized);
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

}