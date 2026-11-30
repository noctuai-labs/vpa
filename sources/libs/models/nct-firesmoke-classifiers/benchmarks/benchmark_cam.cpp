#include <benchmark/benchmark.h>
#include <nct_firesmoke_classifers/model_factories.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/log.hpp>

namespace nct::ml::firesmoke {

static void benchmarkFireSmokeCAMModelRunner(benchmark::State &state) {
  Log::disable();

  auto cuda_parameters = CUDAParameters(0);
  auto model_runner = CAMClassifierFactory::create(cuda_parameters);

  auto batch_size = state.range(0);
  auto frames = std::make_unique<frames::opencv::BatchedFrames>(
      batch_size,
      Resolution(1920, 1080),
      nct::frames::buffer::PixelType::UINT8_RGB
  );

  for (auto _ : state) {  //NOLINT
    auto scores = model_runner->classify(*frames);
  }

}

BENCHMARK(benchmarkFireSmokeCAMModelRunner)
    ->Unit(benchmark::kMillisecond)
    ->Arg(1)
    ->Arg(2)
    ->Arg(3)
    ->Arg(4);
}