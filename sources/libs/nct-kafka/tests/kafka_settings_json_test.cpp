#include <gtest/gtest.h>
#include <nct_kafka/kafka_settings.hpp>
#include <nct_core/serialization.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct {

class KafkaSettingsSerializerTests : public testing::Test {
 protected:
  KafkaSettingsSerializer serializer_;
  test::AssetPathResolver path_resolver_;
};

TEST_F(KafkaSettingsSerializerTests, KafkaSettingsSerializerTests) {
  //  given:
  auto json_content = Filesystem::read_string(path_resolver_.resolve("serialization/settings/full.json"));
  auto kafka_settings = KafkaSettings{"kafka1:9092,kafka2:9092", "not-default", 3};

  //  when:
  auto deserialized = serializer_.from_json_string(json_content);
  auto serialized = serializer_.to_json_string(kafka_settings);

  //  then:
  EXPECT_EQ(deserialized, kafka_settings);
  EXPECT_EQ(nlohmann::json::parse(json_content), nlohmann::json::parse(serialized));
}

TEST_F(KafkaSettingsSerializerTests, KafkaSettingsSerializerTestsNulls1) {
  //  given:
  auto json_content = Filesystem::read_string(path_resolver_.resolve("serialization/settings/with_nulls_1.json"));
  auto kafka_settings = KafkaSettings{"kafka1:9092,kafka2:9092", std::nullopt, 3};

  //  when:
  auto deserialized = serializer_.from_json_string(json_content);
  auto serialized = serializer_.to_json_string(kafka_settings);

  //  then:
  EXPECT_EQ(deserialized, kafka_settings);
  EXPECT_EQ(nlohmann::json::parse(json_content), nlohmann::json::parse(serialized));
}

TEST_F(KafkaSettingsSerializerTests, KafkaSettingsSerializerTestsNulls2) {
  //  given:
  auto json_content = Filesystem::read_string(path_resolver_.resolve("serialization/settings/with_nulls_2.json"));
  auto kafka_settings = KafkaSettings{std::nullopt, std::nullopt, 3};

  //  when:
  auto deserialized = serializer_.from_json_string(json_content);
  auto serialized = serializer_.to_json_string(kafka_settings);

  //  then:
  EXPECT_EQ(deserialized, kafka_settings);
  EXPECT_EQ(nlohmann::json::parse(json_content), nlohmann::json::parse(serialized));
}
}