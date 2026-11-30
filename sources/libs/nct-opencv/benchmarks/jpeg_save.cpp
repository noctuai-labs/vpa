#include <benchmark/benchmark.h>
#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/resizer.hpp>
#include <nct_core/log.hpp>

namespace nct::frames::opencv {

constexpr size_t MAX_BATCH_SIZE = 128;

static void run_for_every_batch_size(benchmark::internal::Benchmark *b) {
  for (auto i = 1; i <= MAX_BATCH_SIZE; i++) {
    b->Arg(i);
  }
};

static void StGCNModelInstanceBenchmark(benchmark::State &state) { Log::disable(); }

static void ResizeFromFHDtoHD(benchmark::State &state) {
  Log::disable();
  auto batch_size = state.range(0);
  std::unique_ptr<IBatchedFrames> inputs =
      std::make_unique<BatchedFrames>(batch_size, Resolution(1920, 1080), buffer::PixelType::UINT8_RGB);
  std::unique_ptr<IBatchedFrames> outputs =
      std::make_unique<BatchedFrames>(batch_size, Resolution(1920, 1080), buffer::PixelType::UINT8_RGB);
  std::unique_ptr<IResizer> resizer = std::make_unique<StraightforwardResizer>();

  for (auto _ : state)                                                            // NOLINT
    auto resizers = resizer->resize(*inputs, *outputs, Interpolation::BILINEAR);  // NOLINT
}

static void JPEGEncodeFHD(benchmark::State &state) {
  Log::disable();
  auto batch_size = state.range(0);
  std::unique_ptr<IBatchedFrames> frames =
      std::make_unique<BatchedFrames>(batch_size, Resolution(1920, 1080), buffer::PixelType::UINT8_RGB);

  for (auto _ : state)                   // NOLINT
    frames->save_to_files("/tmp/", 90);  // NOLINT
}

static void JPEGEncodeHD(benchmark::State &state) {
  Log::disable();
  auto batch_size = state.range(0);
  std::unique_ptr<IBatchedFrames> frames =
      std::make_unique<BatchedFrames>(batch_size, Resolution(1280, 720), buffer::PixelType::UINT8_RGB);

  for (auto _ : state)                   // NOLINT
    frames->save_to_files("/tmp/", 90);  // NOLINT
}

// Register the function as a benchmark
BENCHMARK(ResizeFromFHDtoHD)->Unit(benchmark::kMillisecond)->Apply(run_for_every_batch_size);

// Register the function as a benchmark
BENCHMARK(JPEGEncodeFHD)->Unit(benchmark::kMillisecond)->Apply(run_for_every_batch_size);

// Register the function as a benchmark
BENCHMARK(JPEGEncodeHD)->Unit(benchmark::kMillisecond)->Apply(run_for_every_batch_size);
}