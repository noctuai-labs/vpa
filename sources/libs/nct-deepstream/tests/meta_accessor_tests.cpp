#include <gtest/gtest.h>
#include "test_buffer_provider.hpp"
#include <nct_deepstream/meta/meta_accessor.hpp>

namespace nct::ml::meta {

adm::StreamIDResolver create_resolver(const std::map<uint32_t, UUID> mapping) {
  adm::StreamIDResolver resolver;

  for (const auto& [gst_stream_id, stream_id] : mapping) {
    resolver.register_stream(stream_id, gst_stream_id);
  }
  return resolver;
}
class MetaAccessorEmptyCreationTest : public testing::Test {};

TEST_F(MetaAccessorEmptyCreationTest, CheckCreatingNone) {
  auto nvds_batch_meta_ = TestBufferProvider::create_nvds_meta({});
  auto resolver = create_resolver({});
  DeepstreamMetaAccessor accessor_{resolver, nvds_batch_meta_};

  auto expected = BatchMeta({});
  EXPECT_EQ(accessor_.read(), expected);
}

TEST_F(MetaAccessorEmptyCreationTest, CheckCreatingFewStreams) {
  auto nvds_batch_meta_ = TestBufferProvider::create_nvds_meta({1});
  auto resolver = create_resolver({{1, "abc"}});
  DeepstreamMetaAccessor accessor_{resolver, nvds_batch_meta_};

  auto metadata = accessor_.read();

  EXPECT_TRUE(metadata.contains("abc"));
  EXPECT_EQ(metadata["abc"], FrameMeta{"abc"});
}

class MetaAccessorSaveAndRead : public testing::Test {};

TEST_F(MetaAccessorSaveAndRead, SaveAndReadSingleTelemetry) {
  auto nvds_batch_meta_ = TestBufferProvider::create_nvds_meta({1});
  auto resolver = create_resolver({{1, "abc"}});
  DeepstreamMetaAccessor accessor_{resolver, nvds_batch_meta_};
  const auto base_metadata = accessor_.read();

  // Create new FireSmoke meta
  auto to_save_meta = base_metadata.create_empty_matching();
  to_save_meta["abc"].telemetry.fire_smoke = FireSmokeTelemetryItem{
      FireSmokeTelemetry{DetectionStatus::DETECTED, 0.5, DetectionStatus::DETECTED, 0.5}, FireSmokeSettings{0.7, 0.9}};

  // Add FireSmokeMetadata
  accessor_.update(to_save_meta);

  // Read Again
  auto saved_state = accessor_.read();

  TelemetryAnalytics expected_frame_telemetry;
  expected_frame_telemetry.fire_smoke = FireSmokeTelemetryItem{
      FireSmokeTelemetry{DetectionStatus::DETECTED, 0.5, DetectionStatus::DETECTED, 0.5}, FireSmokeSettings{0.7, 0.9}};
  EXPECT_EQ(saved_state["abc"].telemetry, expected_frame_telemetry);
}

TEST_F(MetaAccessorSaveAndRead, SaveAndReadMultipleTelemetry) {
  auto nvds_batch_meta_ = TestBufferProvider::create_nvds_meta({1});
  auto resolver = create_resolver({{1, "abc"}});
  DeepstreamMetaAccessor accessor_{resolver, nvds_batch_meta_};
  const auto base_metadata = accessor_.read();

  // Create new FireSmoke meta
  auto to_save_meta = base_metadata.create_empty_matching();
  to_save_meta["abc"].telemetry.fire_smoke = FireSmokeTelemetryItem{
      FireSmokeTelemetry{DetectionStatus::DETECTED, 0.5, DetectionStatus::DETECTED, 0.5}, FireSmokeSettings{0.7, 0.9}};

  // Add FireSmokeMetadata
  accessor_.update(to_save_meta);

  auto to_save_second_meta = base_metadata.create_empty_matching();
  to_save_second_meta["abc"].telemetry.tunnel_firesmoke =
      FireSmokeTelemetryItem{FireSmokeTelemetry{DetectionStatus::NOT_DETECTED, 0.0, DetectionStatus::DETECTED, 0.5},
                             FireSmokeSettings{0.7, 0.9}};
  accessor_.update(to_save_second_meta);

  // Read Again
  auto saved_state = accessor_.read();

  TelemetryAnalytics expected_frame_telemetry;
  expected_frame_telemetry.fire_smoke = FireSmokeTelemetryItem{
      FireSmokeTelemetry{DetectionStatus::DETECTED, 0.5, DetectionStatus::DETECTED, 0.5}, FireSmokeSettings{0.7, 0.9}};
  expected_frame_telemetry.tunnel_firesmoke =
      FireSmokeTelemetryItem{FireSmokeTelemetry{DetectionStatus::NOT_DETECTED, 0.0, DetectionStatus::DETECTED, 0.5},
                             FireSmokeSettings{0.7, 0.9}};

  EXPECT_EQ(saved_state["abc"].telemetry, expected_frame_telemetry);
}

TEST_F(MetaAccessorSaveAndRead, SaveAndReadDetections) {
  auto nvds_batch_meta_ = TestBufferProvider::create_nvds_meta({1});
  auto resolver = create_resolver({{1, "abc"}});
  DeepstreamMetaAccessor accessor_{resolver, nvds_batch_meta_};
  const auto base_metadata = accessor_.read();
  const auto ABSOLUTE_BOX = AbsoluteBox(1, 2, 3, 4);
  const auto RELATIVE_BOX = ABSOLUTE_BOX / Resolution{1920, 1080};

  // Create new FireSmoke meta
  auto to_save_meta = base_metadata.create_empty_matching();
  const auto detector_telemetry = DetectorTelemetryItem{
      DetectorTelemetry{{DetectedObject{ObjectLabel::PERSON, 0.1, ABSOLUTE_BOX, RELATIVE_BOX}}}, DetectorSettings{}};

  to_save_meta["abc"].telemetry.detector = detector_telemetry;

  // Add FireSmokeMetadata
  accessor_.update(to_save_meta);

  // Read Again
  auto saved_state = accessor_.read();

  TelemetryAnalytics expected_frame_telemetry;
  expected_frame_telemetry.detector = detector_telemetry;
  EXPECT_EQ(saved_state["abc"].telemetry, expected_frame_telemetry);
}

TEST_F(MetaAccessorSaveAndRead, SaveAndReadDetectionsWithSimulatedTracker) {
  auto nvds_batch_meta_ = TestBufferProvider::create_nvds_meta({1});
  auto resolver = create_resolver({{1, "abc"}});
  DeepstreamMetaAccessor accessor_{resolver, nvds_batch_meta_};
  const auto base_metadata = accessor_.read();
  const auto ABSOLUTE_BOX = AbsoluteBox(1, 2, 3, 4);
  const auto RELATIVE_BOX = ABSOLUTE_BOX / Resolution{1920, 1080};
  const uint64_t GIVEN_ID = 12;

  // Create new FireSmoke meta
  auto to_save_meta = base_metadata.create_empty_matching();

  to_save_meta["abc"].telemetry.detector = DetectorTelemetryItem{
      DetectorTelemetry{{DetectedObject{ObjectLabel::PERSON, 0.1, ABSOLUTE_BOX, RELATIVE_BOX}}}, DetectorSettings{}};

  // Add FireSmokeMetadata
  accessor_.update(to_save_meta);

  // simulate tracker:
  auto nvds_frame_meta = nvds_get_nth_frame_meta(nvds_batch_meta_->frame_meta_list, 0);
  auto obj_meta = static_cast<NvDsObjectMeta*>(nvds_frame_meta->obj_meta_list->data);
  obj_meta->object_id = GIVEN_ID;
  // end of simulated tracker

  // Read Again
  auto saved_state = accessor_.read();

  TelemetryAnalytics expected_frame_telemetry;
  expected_frame_telemetry.detector = DetectorTelemetryItem{
      DetectorTelemetry{{DetectedObject{GIVEN_ID, ObjectLabel::PERSON, 0.1, ABSOLUTE_BOX, RELATIVE_BOX}}},
      DetectorSettings{}};
  EXPECT_EQ(saved_state["abc"].telemetry, expected_frame_telemetry);
}

class MetadataAccessorTimestampTests : public testing::Test {
 protected:
  NvDsBatchMeta* nvds_batch_meta_ = TestBufferProvider::create_nvds_meta({});
  DeepstreamMetaAccessor accessor_{adm::StreamIDResolver{}, nvds_batch_meta_};
};

TEST_F(MetadataAccessorTimestampTests, WhenTimestampNotSetExpectEmpty) {
  const auto read_meta = accessor_.read();
  EXPECT_TRUE(!read_meta.get_creation_timestamp().has_value());
}

TEST_F(MetadataAccessorTimestampTests, WhenTimestampSetExpectMetaHasTimestampValue) {
  //  when:
  accessor_.set_creation_timestamp();
  //  then:
  const auto read_meta = accessor_.read();
  EXPECT_TRUE(read_meta.get_creation_timestamp().has_value());
}

TEST_F(MetadataAccessorTimestampTests, WhenTryToSetTimestampTwiceExpectThrow) {
  //  when:
  accessor_.set_creation_timestamp();
  //  then:
  EXPECT_THROW(accessor_.set_creation_timestamp(), NoctuaiError);
}

}