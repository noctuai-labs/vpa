#include <benchmark/benchmark.h>
#include <nct_firesmoke_classifers/model_factories.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/log.hpp>

namespace nct::ml::firesmoke {

static void benchmarkFireSmokeModelRunner(benchmark::State &state) {
  Log::disable();

  auto cuda_parameters = CUDAParameters(0);
  auto model_runner = ClassifierFactory::create(cuda_parameters);

  auto batch_size = state.range(0);
  auto frames = std::make_unique<frames::opencv::BatchedFrames>(
      batch_size,
      Resolution(1920, 1080),
      nct::frames::buffer::PixelType::UINT8_RGB
  );

  std::vector<ml::FiresmokeScore> scores(batch_size);
  for (auto _ : state) {  //NOLINT
    model_runner->classify(*frames,scores);
  }

}

BENCHMARK(benchmarkFireSmokeModelRunner)
    ->Unit(benchmark::kMillisecond)
    ->Arg(1)
    ->Arg(2)
    ->Arg(3)
    ->Arg(4);
}