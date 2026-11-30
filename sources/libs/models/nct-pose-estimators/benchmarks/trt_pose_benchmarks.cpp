#include <benchmark/benchmark.h>
#include <nct_pose_estimators/model_factory.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/log.hpp>

namespace nct::ml::pose {

constexpr size_t MAX_BATCH_SIZE = 40;

static void run_for_every_batch_size(benchmark::internal::Benchmark *b) {
  for (auto i = 1; i <= MAX_BATCH_SIZE; i++) {
    b->Arg(i);
  }
};

static void TRTPoseModelInstanceBenchmark(benchmark::State &state) {
  Log::disable();
  auto cuda_parameters = CUDAParameters(0);
  auto model_instance = ModelFactory::create_model_instance(cuda_parameters);

  auto batch_size = state.range(0);

  auto input = Tensor4D<float>(
      MAX_BATCH_SIZE, 224, 224, 3
  );
  auto paf = Tensor4D<float>(
      MAX_BATCH_SIZE, 42, 56, 56
  );
  auto cmap = Tensor4D<float>(
      MAX_BATCH_SIZE, 18, 56, 56
  );
  auto io_buffers = DefaultModelIOBuffers({input, cmap, paf});

  for (auto _ : state) // NOLINT
    model_instance->run(io_buffers, batch_size); //NOLINT
}

static void TRTPoseModelRunnerBenchmark(benchmark::State &state) {
  Log::disable();
  auto cuda_parameters = CUDAParameters(0);
  auto model_runner = ModelFactory::create(cuda_parameters);

  auto batch_size = state.range(0);
  auto frames = frames::opencv::BatchedFrames(batch_size, Resolution(1920, 1080), frames::buffer::PixelType::UINT8_RGB);
//  auto sequences = std::vector<SkeletonSequence>(batch_size);

  for (auto _ : state) // NOLINT
    auto skeletons = model_runner->estimate(frames); //NOLINT
}

// Register the function as a benchmark
BENCHMARK(TRTPoseModelInstanceBenchmark)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);

// Register the function as a benchmark
BENCHMARK(TRTPoseModelRunnerBenchmark)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);
}