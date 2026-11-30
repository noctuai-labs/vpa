#include <benchmark/benchmark.h>
#include <nct_detectors/model_runner_factory.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/ml/tensor_creator.hpp>
#include <nct_core/log.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {
constexpr size_t MAX_BATCH_SIZE = 40;

static void run_for_every_batch_size(benchmark::internal::Benchmark *b) {
  for (auto i = 1; i <= MAX_BATCH_SIZE; i++) {
    b->Arg(i);
  }
};

static void YoloxFallDetectionModelInstanceBenchmark(benchmark::State &state) {
  Log::disable();
  auto cuda_parameters = CUDAParameters(0);

  auto model_instance = DetectorModelRunnerFactory::create_model_instance(cuda_parameters, "FallDetection");
  const auto &model_settings = model_instance->model_settings;

  auto input = TensorCreator<float>::create_4d("images", model_settings);
  auto boxes = TensorCreator<float>::create_3d("boxes", model_settings);
  auto classes = TensorCreator<int>::create_2d("classes", model_settings);
  auto scores = TensorCreator<float>::create_2d("scores", model_settings);

  auto model_io_buffers = DefaultModelIOBuffers(TensorRefVector({input, scores, classes, boxes}));
  auto batch_size = state.range(0);

  for (auto _ : state) // NOLINT
    model_instance->run(model_io_buffers, batch_size);
}


static void YoloxFallDetectionModelRunnerBenchmark(benchmark::State &state) {
  Log::disable();
  test::AssetPathResolver path_resolver;
  auto cuda_parameters = CUDAParameters(0);

  auto model_runner = DetectorModelRunnerFactory::create(cuda_parameters, "FallDetection");
  auto batch_size = state.range(0);

  auto frame = frames::opencv::Frame(
      path_resolver.resolve("2_people_all_items_changed.jpg"),
      "dummy_stream_uuid"
  );

  auto single_frame_settings = settings::DetectorSettingsValues{
      0.25, 0.45, false, 15, {ml::ObjectLabel::PERSON}
  };

  std::vector<frames::opencv::Frame> frames;
  std::vector<settings::DetectorSettingsValues> settings;

  for (auto i = 0; i < batch_size; i++) {
    frames.push_back(frame);
    settings.push_back(single_frame_settings);
  }
  auto batched_frames = frames::opencv::BatchedFrames(std::move(frames));

  for (int i = 0; i < 50; i++) { // warmup
    auto detections = model_runner->detect_objects(batched_frames, settings); // NOLINT
  }

  for (auto _ : state) // NOLINT
    auto detections = model_runner->detect_objects(batched_frames, settings); // NOLINT
}

// Register the function as a benchmark
BENCHMARK(YoloxFallDetectionModelInstanceBenchmark)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);

// Register the function as a benchmark
BENCHMARK(YoloxFallDetectionModelRunnerBenchmark)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);
}