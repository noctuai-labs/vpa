#include <gtest/gtest.h>
#include <nct_settings/analytics/module.hpp>
#include <nct_core/tests/assets.hpp>
#include <nct_core/utils/filesystem.hpp>

namespace nct::settings {

struct MockSettings {
  double mock_val;

  bool operator==(const MockSettings& rhs) const { return mock_val == rhs.mock_val; }
  bool operator!=(const MockSettings& rhs) const { return !(rhs == *this); }
};

class MockSettingsSerializer : public Serializer<MockSettings> {
 public:
  MockSettings from_json(const nlohmann::json& json) const override { return MockSettings{json.at("mockVal")}; }
  nlohmann::json to_json(const MockSettings& object) const override {
    auto json = nlohmann::json::object();
    json["mockVal"] = object.mock_val;
    return json;
  }
};

using SOTModule = Module<MockSettings>;

class ModuleSerializerTests : public testing::Test {
 protected:
  test::AssetPathResolver path_resolver_;
  ModuleSerializer<MockSettings, MockSettingsSerializer> serializer;
};

TEST_F(ModuleSerializerTests, CheckSerializationDeserialization) {
  const auto json_string = Filesystem::read_string(path_resolver_.resolve("module/mocked.json"));
  const auto expected = SOTModule{{{"stream_1", MockSettings{9.0}}}};

  const auto deserializerd = serializer.from_json_string(json_string);
  const auto serializerd = serializer.to_json_string(expected);

  // then:

  EXPECT_EQ(expected, deserializerd);
  EXPECT_EQ(nlohmann::json::parse(json_string), nlohmann::json::parse(serializerd));
}

TEST_F(ModuleSerializerTests, CheckEnabledStreams) {
  const auto module = SOTModule{{{"stream_1", MockSettings{9.0}}}};

  EXPECT_TRUE(module.is_stream_enabled("stream_1"));
  EXPECT_FALSE(module.is_stream_enabled("stream_2"));
}

TEST_F(ModuleSerializerTests, CheckAddingStream) {
  auto module = SOTModule{{{"stream_1", MockSettings{9.0}}}};

  EXPECT_TRUE(module.is_stream_enabled("stream_1"));
  EXPECT_FALSE(module.is_stream_enabled("stream_2"));

  module.enable("stream_2", MockSettings{10.0});

  EXPECT_TRUE(module.is_stream_enabled("stream_1"));
  EXPECT_TRUE(module.is_stream_enabled("stream_2"));
}

TEST_F(ModuleSerializerTests, CheckRemovingStream) {
  auto module = SOTModule{{{"stream_1", MockSettings{9.0}}}};

  EXPECT_TRUE(module.is_stream_enabled("stream_1"));

  module.disable("stream_1");
  EXPECT_FALSE(module.is_stream_enabled("stream_1"));
}

TEST_F(ModuleSerializerTests, CheckUpdatingStream) {
  auto module = SOTModule{{{"stream_1", MockSettings{9.0}}}};

  EXPECT_TRUE(module.is_stream_enabled("stream_1"));

  module.enable("stream_1", MockSettings{10.0});

  EXPECT_TRUE(module.is_stream_enabled("stream_1"));
  EXPECT_EQ(module.at("stream_1"), MockSettings{10.0});
}
}