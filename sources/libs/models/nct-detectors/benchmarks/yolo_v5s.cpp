#include <benchmark/benchmark.h>
#include <nct_detectors/model_runner_factory.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/log.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::ml {
constexpr size_t MAX_BATCH_SIZE = 40;

static void run_for_every_batch_size(benchmark::internal::Benchmark *b) {
  for (auto i = 1; i <= MAX_BATCH_SIZE; i++) {
    b->Arg(i);
  }
};

static void Yolov5sModelInstanceBenchmark(benchmark::State &state) {
  Log::disable();
  auto cuda_parameters = CUDAParameters(0);

  auto model_instance =
      DetectorModelRunnerFactory::create_model_instance(cuda_parameters, "yoloV5S");

  auto &input_shape = model_instance->model_settings.input_shape;
  auto input = Tensor4D<float>(MAX_BATCH_SIZE, input_shape[1], input_shape[2], input_shape[3]);
  auto boxes = Tensor3D<float>(MAX_BATCH_SIZE, 13167, 4);
  auto classes = Tensor2D<int>(MAX_BATCH_SIZE, 13167);
  auto scores = Tensor2D<float>(MAX_BATCH_SIZE, 13167);

  auto model_io_buffers = DefaultModelIOBuffers(TensorRefVector({input, scores, classes, boxes}));
  auto batch_size = state.range(0);

  for (int i = 0; i < 50; i++) { // warmup
    model_instance->run(model_io_buffers, batch_size);
  }

  for (auto _ : state) // NOLINT
    model_instance->run(model_io_buffers, batch_size);
}

static void Yolov5sModelRunnerBenchmark(benchmark::State &state) {
  Log::disable();
  test::AssetPathResolver path_resolver;
  auto cuda_parameters = CUDAParameters(0);

  auto model_runner = DetectorModelRunnerFactory::create(cuda_parameters, "yoloV5S");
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
BENCHMARK(Yolov5sModelInstanceBenchmark)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);

// Register the function as a benchmark
BENCHMARK(Yolov5sModelRunnerBenchmark)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);
}