#include <benchmark/benchmark.h>
#include <nct_appearance_anomaly_classifier//model_runner_factory.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_core/log.hpp>

namespace nct::ml {

static void benchmarkAppearanceAnomalyModelRunner(benchmark::State &state) {
  Log::disable();

  auto cuda_parameters = CUDAParameters(0);
  static auto model_settings_reader = settings::FileSettingsReader<settings::Model>(
      std::make_unique<settings::JSONModelSerializer>()
  );
  auto model_runner = AppearanceAnomalyModelRunnerFactory::get(
      model_settings_reader.read("/etc/noctuai/appearanceanomaly/model.json"),
      cuda_parameters
  );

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

BENCHMARK(benchmarkAppearanceAnomalyModelRunner)
    ->Unit(benchmark::kMillisecond)
    ->Arg(1)
    ->Arg(2)
    ->Arg(3)
    ->Arg(4);
}