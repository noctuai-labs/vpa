#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <nct_administration/pipeline_manager.hpp>
#include <nct_administration/context.hpp>

namespace nct::adm {

using namespace settings;
using namespace ml;

using testing::_;

class PipelineMock : public IPipeline {
 public:
  MOCK_METHOD(void, start, (), (override));
  MOCK_METHOD(void, stop, (), (override));
  MOCK_METHOD(void, snapshot, (const std::string &name), (const, override));
  MOCK_METHOD(void, add_source_stream, (const StreamEntity &stream_entity), (override));
  MOCK_METHOD(void, remove_source_stream, (const UUID &stream_uuid), (override));
  MOCK_METHOD(bool, has_stream, (const UUID &stream_uuid), (const, override));
  MOCK_METHOD(void, add_result_probe, (const ResultProbe &probe), (override));
  MOCK_METHOD(void, update_analytics_settings, (const AnalyticModules &modules), (override));
  MOCK_METHOD(void, reset_stream, (const UUID &), (override));
};

class PipelineManagerTests : public testing::Test {
 protected:
  UUID TEST_UUID = "464dc055-a7e7-42b8-a9d0-6f3953f6dfc5";
  UUID TEST_UUID_2 = "6e983226-5ea3-11ed-9b6a-0242ac120002";
  Analytics ANALYTICS_ONLY_FIRESMOKE = {AnalyticTask::FireSmoke};
  Analytics ANALYTICS_ONLY_FALLDETECTION = {AnalyticTask::FallDetection};
  Analytics ANALYTICS_BOTH = {AnalyticTask::FireSmoke, AnalyticTask::FallDetection};

  StreamAnalytics STREAM_ANALYTICS_ONLY_FIRESMOKE = StreamAnalytics{FireSmokeSettings()};
  StreamAnalytics STREAM_ANALYTICS_ONLY_FALLDETECTION = StreamAnalytics{std::nullopt, FallDetectionSettings()};
  StreamAnalytics STREAM_ANALYTICS_BOTH = StreamAnalytics{FireSmokeSettings(), FallDetectionSettings()};
  StreamSettings STREAM{"rtsp://127.0.0.1"};

 public:
  void SetUp() override {
    adm::Context &context = adm::Context::get_instance();
    context.settings_manager = SettingsManager();
  }
};

TEST_F(PipelineManagerTests, CheckEmptyPipelineAllThrow) {
  //  given:
  auto pipeline_manager = PipelineManager();

  //  when:
  EXPECT_THROW(pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE),
               PipelineManagerNotInitialized);
  EXPECT_THROW(pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FIRESMOKE), PipelineManagerNotInitialized);
  EXPECT_THROW(pipeline_manager.update_analytics(TEST_UUID, STREAM_ANALYTICS_ONLY_FIRESMOKE),
               PipelineManagerNotInitialized);
  EXPECT_THROW(pipeline_manager.snapshot("/tmp/pipeline_snapshot"), PipelineManagerNotInitialized);
}

TEST_F(PipelineManagerTests, CheckAddingAnalyticFirstTimeCallsAdding) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();
  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(1);
  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);
}

TEST_F(PipelineManagerTests, CheckAddingAnalyticForTheSameStreamDoesNotTriggerAdding) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();
  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(2);  // Once per analytic

  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FALLDETECTION);
}

TEST_F(PipelineManagerTests, CheckAddingAnalyticSecondAfterRemoveal) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(2);
  EXPECT_CALL(*pipeline, remove_source_stream(TEST_UUID)).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(3);  // 2 times on adding stream + once on removal.

  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);
  pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FIRESMOKE);
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);
}

TEST_F(PipelineManagerTests, CheckAddingTheSameAnalyticTwiceThrows) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(1);

  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);
  EXPECT_THROW(pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE),
               AnalyticAlreadyEnabled);
  EXPECT_THROW(pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_BOTH), AnalyticAlreadyEnabled);
}

TEST_F(PipelineManagerTests, CheckDisablingAnalyticRemovesTheStream) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, remove_source_stream(TEST_UUID)).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(2);

  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);
  pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FIRESMOKE);
}

TEST_F(PipelineManagerTests, CheckDisablingSecondAnalyticDoesNotRemoveTheStream) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, remove_source_stream(TEST_UUID)).Times(0);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(3);

  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FALLDETECTION);
  pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FIRESMOKE);
}

TEST_F(PipelineManagerTests, CheckDisablingLastAnalyticRemovesStream) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, remove_source_stream(TEST_UUID)).Times(0);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(2);

  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_BOTH);
  pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FIRESMOKE);
}

TEST_F(PipelineManagerTests, CheckDisablingEveryLastAnalyticRemovesStream) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, remove_source_stream(TEST_UUID)).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(4);

  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FALLDETECTION);
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);
  pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FIRESMOKE);
  pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FALLDETECTION);
}

TEST_F(PipelineManagerTests, CheckDisablingEveryLastAtOnceRemovesStream) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, remove_source_stream(TEST_UUID)).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(2);

  // when:
  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_BOTH);
  pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_BOTH);
}

TEST_F(PipelineManagerTests, CheckDisablingUnknownStreamThrows) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_THROW(pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FIRESMOKE), UnknownStreamError);
}

TEST_F(PipelineManagerTests, CheckDisablingNotRunningTaskThrows) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(1);

  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);

  EXPECT_THROW(pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_ONLY_FALLDETECTION), AnalyticWasNotEnabled);
  EXPECT_THROW(pipeline_manager.disable_analytics(TEST_UUID, ANALYTICS_BOTH), AnalyticWasNotEnabled);
}

TEST_F(PipelineManagerTests, CheckUpdatingNotRunningTaskThrows) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  EXPECT_CALL(*pipeline, add_source_stream(StreamEntity{TEST_UUID, STREAM})).Times(1);
  EXPECT_CALL(*pipeline, update_analytics_settings(_)).Times(1);

  pipeline_manager.enable_analytics(TEST_UUID, STREAM, STREAM_ANALYTICS_ONLY_FIRESMOKE);

  EXPECT_THROW(pipeline_manager.update_analytics(TEST_UUID, STREAM_ANALYTICS_ONLY_FALLDETECTION),
               AnalyticWasNotEnabled);
  EXPECT_THROW(pipeline_manager.update_analytics(TEST_UUID, STREAM_ANALYTICS_BOTH), AnalyticWasNotEnabled);
}

TEST_F(PipelineManagerTests, CheckUpdatingUnknownStreamThrows) {
  // given:
  auto pipeline = std::make_shared<::testing::NiceMock<PipelineMock>>();
  auto pipeline_manager = PipelineManager();

  pipeline_manager.initialize(pipeline);

  //  then:
  EXPECT_THROW(pipeline_manager.update_analytics(TEST_UUID, STREAM_ANALYTICS_ONLY_FIRESMOKE), UnknownStreamError);
}

}