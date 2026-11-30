#include <gtest/gtest.h>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/tests/assets.hpp>
#include <nct_firesmoke_classifers/model_factories.hpp>
#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct::ml::firesmoke {

using nct::frames::opencv::BatchedFrames;
using nct::frames::opencv::Frame;
using nct::test::AssetPathResolver;

struct FrameTestData {
  std::string image_path;
  FiresmokeScore expected_score;
};

struct TestData {
  Variant model_variant;
  std::vector<FrameTestData> frame_test_data;
  float tolerance = 0.015f;
};

class ModelRunnerTests {
 public:
  CUDAParameters cuda_parameters_ = CUDAParameters(0);
  AssetPathResolver path_resolver_;
};

BatchedFrames read_frames(const std::vector<FrameTestData> &test_data, const AssetPathResolver &path_resolver) {
  auto frames = std::vector<Frame>();
  std::transform(test_data.begin(),
                 test_data.end(),
                 std::back_inserter(frames),
                 [&path_resolver](const FrameTestData &item) {
                   return Frame(path_resolver.resolve(item.image_path),item.image_path);
                 });
  return BatchedFrames(std::move(frames));
}

void check_output_with_tolerance(const FiresmokeScore &score,
                                 const FiresmokeScore &expected,
                                 float prob_tolerance) {
  EXPECT_NEAR(score.fire, expected.fire, prob_tolerance);
  EXPECT_NEAR(score.smoke, expected.smoke, prob_tolerance);
  EXPECT_EQ(score.suspected_box, expected.suspected_box);
}

class FiresmokeClassifierTests : public ModelRunnerTests, public testing::TestWithParam<TestData> {

};

class FiresmokeCAMClassifierTests : public ModelRunnerTests, public testing::TestWithParam<TestData> {

};

TEST_P(FiresmokeClassifierTests, CheckModelConfidences) {
//  given:
  auto test_params = GetParam();

  auto batched_frames = read_frames(test_params.frame_test_data, path_resolver_);
  auto model_runner = ClassifierFactory::create(cuda_parameters_, test_params.model_variant);
  auto batch_size = batched_frames.get_frame_count();

//  when:
  auto results = std::vector<FiresmokeScore>(batch_size);
  model_runner->classify(batched_frames, results);

//  then:
  ASSERT_EQ(test_params.frame_test_data.size(), results.size());

  for (auto i = 0; i < batch_size; i++) {
    Log::info(fmt::format("Frame: {} Expected: {}, Actual: {}", test_params.frame_test_data[i].image_path, test_params.frame_test_data[i].expected_score, results[i]));
    check_output_with_tolerance(results[i], test_params.frame_test_data[i].expected_score, test_params.tolerance);
  }
}

TEST_P(FiresmokeCAMClassifierTests, CheckModelConfidencesCAM) {
  auto test_params = GetParam();

  auto batched_frames = read_frames(test_params.frame_test_data, path_resolver_);
  auto model_runner = CAMClassifierFactory::create(cuda_parameters_, test_params.model_variant);

//  when:
  auto results = model_runner->classify(batched_frames);

//  then:
  ASSERT_EQ(test_params.frame_test_data.size(), results.size());
  auto batch_size = results.size();

  for (auto i = 0; i < batch_size; i++) {
    Log::info(fmt::format("Frame: {} Expected: {}, Actual: {}", test_params.frame_test_data[i].image_path, test_params.frame_test_data[i].expected_score, results[i]));
    check_output_with_tolerance(results[i], test_params.frame_test_data[i].expected_score, test_params.tolerance);
  }
}

INSTANTIATE_TEST_SUITE_P(
    FiresmokeModelRunners,
    FiresmokeClassifierTests,
    testing::Values(
        TestData{
            Variant::Standard,
            {
                FrameTestData{"standard/54a654938734f527.jpg",
                              FiresmokeScore{0.95391273f, 0.057441384f}}
            }
        },
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/augmented_frame_005063.jpg",
                              FiresmokeScore{0.02446853183209896f, 0.9027825593948364f}}
            }
        },
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/augmented_frame_000012.jpg",
                              FiresmokeScore{0.024573592469096184f, 0.029423600062727928f}}
            }
        },
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/augmented_frame_005105.jpg",
                              FiresmokeScore{0.023954108357429504f, 0.994486391544342f}}
            }
        },
        // check if batching works fine
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/augmented_frame_005063.jpg",
                              FiresmokeScore{0.02446853183209896f, 0.9027825593948364f}},
                FrameTestData{"tunnels/augmented_frame_000012.jpg",
                              FiresmokeScore{0.024573592469096184f, 0.029423600062727928f}},
                FrameTestData{"tunnels/augmented_frame_005105.jpg",
                              FiresmokeScore{0.023954108357429504f, 0.994486391544342f}}
            }
        },
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/B1 Loc 2 480ft PTZ_Smoke Detected_2023-04-04 152935 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 2 480ft PTZ_Smoke Detected_2023-04-04 152940 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 3 930ft PTZ_Fire Detected_2023-04-04 160118 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 4 1350ft PTZ_Fire Detected_2023-04-04 153749 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 4 1350ft PTZ_Fire Detected_2023-04-04 153755 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 5 1950ft PTZ_Fire Detected_2023-04-04 153211 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 5 1950ft PTZ_Fire Detected_2023-04-04 153216 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 6 2570ft E VFSD_Smoke Detected_2023-04-04 160815 -0700.jpg", FiresmokeScore{0, 0}},
            },
            0.08f
        }
    )
);

INSTANTIATE_TEST_SUITE_P(
    FiresmokeModelRunners,
    FiresmokeCAMClassifierTests,
    testing::Values(
        TestData{
            Variant::Standard,
            {FrameTestData{"standard/54a654938734f527.jpg",
                           FiresmokeScore{0.95391273f, 0.057441384f, AbsoluteBox(192, 256, 767, 1023)}}}
        },
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/train/smoke/augmented_frame_005091.jpg",
                              FiresmokeScore{0.0f, 1.0f}},
                FrameTestData{"tunnels/train/smoke/augmented_frame_005076.jpg",
                              FiresmokeScore{0.0f, 1.f}},
                FrameTestData{"tunnels/train/smoke/augmented_frame_005069.jpg",
                              FiresmokeScore{0.0f, 1.f}},
                FrameTestData{"tunnels/train/neutral/augmented_frame_000002.jpg",
                              FiresmokeScore{0.0f, 0.f}},
                FrameTestData{"tunnels/train/neutral/augmented_frame_000012.jpg",
                              FiresmokeScore{0.0f, 0.f}},
                FrameTestData{"tunnels/train/neutral/augmented_frame_000095.jpg",
                              FiresmokeScore{0.0f, 0.f}},
                FrameTestData{"tunnels/train/neutral/augmented_frame_000125.jpg",
                              FiresmokeScore{0.0f, 0.f}},
            },
            0.15f
        },
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/augmented_frame_005063.jpg",
                              FiresmokeScore{0.02446853183209896f, 0.9027825593948364f, AbsoluteBox(0, 0, 1516, 638)}}
            }
        },
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/augmented_frame_005105.jpg",
                              FiresmokeScore{0.023954108357429504f, 0.994486391544342f, AbsoluteBox(199, 0, 1597, 899)}}
            }
        },
        TestData{
            Variant::Tunnel,
            {
                FrameTestData{"tunnels/B1 Loc 2 480ft PTZ_Smoke Detected_2023-04-04 152935 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 2 480ft PTZ_Smoke Detected_2023-04-04 152940 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 3 930ft PTZ_Fire Detected_2023-04-04 160118 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 4 1350ft PTZ_Fire Detected_2023-04-04 153749 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 4 1350ft PTZ_Fire Detected_2023-04-04 153755 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 5 1950ft PTZ_Fire Detected_2023-04-04 153211 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 5 1950ft PTZ_Fire Detected_2023-04-04 153216 -0700.jpg", FiresmokeScore{0, 0}},
                FrameTestData{"tunnels/B1 Loc 6 2570ft E VFSD_Smoke Detected_2023-04-04 160815 -0700.jpg", FiresmokeScore{0, 0}},
            },
            0.08f
        }
    )
);

}