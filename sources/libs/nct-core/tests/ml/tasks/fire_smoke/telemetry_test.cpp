#include <gtest/gtest.h>

#include <nct_core/ml/tasks/firesmoke.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {

struct FireSmokeTelemetryTestData {
  std::string path;
  FireSmokeTelemetryItem telemetry_item;
};

class FireSmokeTelemetrySerializationTest : public ::testing::TestWithParam<FireSmokeTelemetryTestData> {
 protected:
  FireSmokeTelemetryItemSerializer serializer_;
  test::AssetPathResolver path_resolver_{"ml/fire_smoke/telemetry"};
};

TEST_P(FireSmokeTelemetrySerializationTest, CheckSerializationDeserialization) {
  const auto& params = GetParam();
  const auto json_content = Filesystem::read_string(path_resolver_.resolve(params.path));
  auto& expected = params.telemetry_item;

  auto deserialized = serializer_.from_json_string(json_content);
  auto serialized = serializer_.to_json_string(expected);

  EXPECT_EQ(expected, deserialized);
  EXPECT_EQ(nlohmann::json::parse(serialized), nlohmann::json::parse(json_content));
}

namespace {
const FireSmokeSettings SETTINGS{0.5f, 1.0f, ConstRatioROIRect(RelativePoint(0.f, 0.f), RelativePoint(1.0f, 1.0f))};
const FireSmokeSettings SETTINGS_QUARTER{0.5f, 1.0f,
                                         ConstRatioROIRect(RelativePoint(0.f, 0.f), RelativePoint(.5f, .5f))};
}

INSTANTIATE_TEST_SUITE_P(
    FireSmokeTelemetrySerializationTest, FireSmokeTelemetrySerializationTest,
    ::testing::Values(
        FireSmokeTelemetryTestData{"none_detected.json",
                                   FireSmokeTelemetryItem{FireSmokeTelemetry{ml::DetectionStatus::NOT_DETECTED, 0.5f,
                                                                             ml::DetectionStatus::NOT_DETECTED, 0.5f},
                                                          SETTINGS}},
        FireSmokeTelemetryTestData{"none_detected_different_roi.json",
                                   FireSmokeTelemetryItem{FireSmokeTelemetry{ml::DetectionStatus::NOT_DETECTED, 0.5f,
                                                                             ml::DetectionStatus::NOT_DETECTED, 0.5f},
                                                          SETTINGS_QUARTER}},
        FireSmokeTelemetryTestData{"fire_detected.json",
                                   FireSmokeTelemetryItem{FireSmokeTelemetry{ml::DetectionStatus::DETECTED, 1.0f,
                                                                             ml::DetectionStatus::NOT_DETECTED, 0.5f},
                                                          SETTINGS}},
        FireSmokeTelemetryTestData{"smoke_detected.json",
                                   FireSmokeTelemetryItem{FireSmokeTelemetry{ml::DetectionStatus::NOT_DETECTED, 0.5f,
                                                                             ml::DetectionStatus::DETECTED, 1.0f},
                                                          SETTINGS}}));
}