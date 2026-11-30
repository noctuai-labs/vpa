#include <gtest/gtest.h>

#include <nct_core/meta/batch_meta.hpp>

namespace nct::ml::meta {

class ABatchMetaTests : public testing::Test {
 protected:
  const UUID TEST_UUID_1 = "4cebc35b-c990-43a5-a7b7-8be68002c261";
  const UUID TEST_UUID_2 = "fc22f3b1-f8d8-49a4-893c-90a68c08e697";
};

TEST_F(ABatchMetaTests, CheckThrowsOnNotFound) {
  //  given:
  auto batch_meta = BatchMeta({});
  const auto &batch_meta_const = batch_meta;

  //  then:
  EXPECT_THROW(auto &frame_meta = batch_meta[TEST_UUID_1], InvalidIDError);
  EXPECT_THROW(auto &frame_meta = batch_meta_const[TEST_UUID_1], InvalidIDError);
}

TEST_F(ABatchMetaTests, CheckIfReturnsCorrect) {
  //  given:
  auto first_frame_meta = FrameMeta();
  auto second_frame_meta = FrameMeta();
  second_frame_meta.telemetry.fire_smoke = FireSmokeTelemetryItem{
      FireSmokeTelemetry{ml::DetectionStatus::DETECTED, 0.7f, ml::DetectionStatus::NOT_DETECTED, 0.9f},
      FireSmokeSettings{}};

  auto frame_meta_map = std::map<UUID, FrameMeta>({
      {TEST_UUID_1, first_frame_meta},
      {TEST_UUID_2, second_frame_meta},
  });

  auto batch_meta = BatchMeta(std::move(frame_meta_map));

  //  then:
  EXPECT_EQ(batch_meta[TEST_UUID_1], first_frame_meta);
  EXPECT_EQ(const_cast<const BatchMeta &>(batch_meta)[TEST_UUID_1], first_frame_meta);

  EXPECT_EQ(batch_meta[TEST_UUID_2], second_frame_meta);
  EXPECT_EQ(const_cast<const BatchMeta &>(batch_meta)[TEST_UUID_2], second_frame_meta);
}

class BatchMetaTimestampTest : public testing::Test {
 protected:
  BatchMeta unit_{{}};
  const datetime::HighResolutionTimestamp creation_timestamp_ = datetime::high_resolution_now();
};

TEST_F(BatchMetaTimestampTest, WhenDefaultCreationTimestampExpectEmpty) {
  EXPECT_TRUE(!unit_.get_creation_timestamp().has_value());
}

TEST_F(BatchMetaTimestampTest, WhenCreationTimestampSetExpectGetCorrectValue) {
  //  when:
  unit_.set_creation_timestamp(creation_timestamp_);

  //  then:
  EXPECT_EQ(unit_.get_creation_timestamp().value(), creation_timestamp_);
}

TEST_F(BatchMetaTimestampTest, WhenTryToSetTimestampTwiceExpectThrow) {
  //  when:
  unit_.set_creation_timestamp(creation_timestamp_);

  //  then:
  EXPECT_THROW(unit_.set_creation_timestamp(creation_timestamp_), NoctuaiError);
}
}