#include <benchmark/benchmark.h>
#include <nct_fall_classifiers/fall_model_factories.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/log.hpp>

namespace nct::ml::fall_detection {

constexpr unsigned int MAX_BATCH_SIZE = 128;

static void run_for_every_batch_size(benchmark::internal::Benchmark *b) {
  for (auto i = 1; i <= MAX_BATCH_SIZE; i++) {
    b->Arg(i);
  }
};

static void FallClassifierModelInstance(benchmark::State &state) {
  Log::disable();

  auto cuda_parameters = CUDAParameters(0);
  auto model_instance = FallClassifierModelRunnerFactory::create_model_instance(cuda_parameters, Variant::Standard);

  auto batch_size = state.range(0);
  auto& input_shape = model_instance->model_settings.input_shape;
  auto input = Tensor4D<float>(MAX_BATCH_SIZE, input_shape[1], input_shape[2], input_shape[3]);
  auto scores = Tensor1D<float>(MAX_BATCH_SIZE);

  auto model_io_buffers = DefaultModelIOBuffers(TensorRefVector({input, scores}));

  for (auto _ : state) {  //NOLINT
    model_instance->run(model_io_buffers, batch_size);
  }
}

static void FallClassifierModelRunner(benchmark::State &state) {
  Log::disable();

  auto cuda_parameters = CUDAParameters(0);
  auto model_runner = FallClassifierModelRunnerFactory::create(cuda_parameters, Variant::Standard);

  auto batch_size = state.range(0);

  auto frames = std::make_unique<frames::opencv::BatchedFrames>(
      batch_size,
      Resolution(1920, 1080),
      frames::buffer::PixelType::UINT8_RGB
  );

  for (auto _ : state) {  //NOLINT
    auto scores = model_runner->classify(*frames);
  }

}

BENCHMARK(FallClassifierModelInstance)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);
BENCHMARK(FallClassifierModelRunner)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);
}