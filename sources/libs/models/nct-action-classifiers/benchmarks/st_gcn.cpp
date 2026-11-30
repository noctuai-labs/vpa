#include <benchmark/benchmark.h>
#include <nct_action_classifiers/model_factory.hpp>
#include <nct_core/ml/tasks/action_recognition.hpp>
#include <nct_core/log.hpp>

namespace nct::ml::har {

constexpr size_t MAX_BATCH_SIZE = 128;

static void run_for_every_batch_size(benchmark::internal::Benchmark *b) {
  for (auto i = 1; i <= MAX_BATCH_SIZE; i++) {
    b->Arg(i);
  }
};

static void StGCNModelInstanceBenchmark(benchmark::State &state) {
  Log::disable();
  auto cuda_parameters = CUDAParameters(0);
  auto model_instance = ModelFactory::create_model_instance(cuda_parameters);

  auto batch_size = state.range(0);

  auto inputs = Tensor4D<float>(
      MAX_BATCH_SIZE, 2, 80, 18
  );
  auto outputs = Tensor2D<float>(
      MAX_BATCH_SIZE, 5
  );
  auto io_buffers = DefaultModelIOBuffers({inputs, outputs});

  for (auto _ : state) // NOLINT
    model_instance->run(io_buffers, batch_size); //NOLINT
}

static void StGCNModelRunnerBenchmark(benchmark::State &state) {
  Log::disable();
  auto cuda_parameters = CUDAParameters(0);
  auto model_runner = ModelFactory::create(cuda_parameters);

  auto batch_size = state.range(0);
  auto sequences = std::vector<SkeletonSequence>(batch_size);

  for (auto _ : state) // NOLINT
    auto actions_batch = model_runner->run(to_sequence_references(sequences)); //NOLINT
}

// Register the function as a benchmark
BENCHMARK(StGCNModelInstanceBenchmark)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);

// Register the function as a benchmark
BENCHMARK(StGCNModelRunnerBenchmark)
    ->Unit(benchmark::kMillisecond)
    ->Apply(run_for_every_batch_size);
}