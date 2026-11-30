#include <benchmark/benchmark.h>
#include <nct_detectors/postprocessing/nms_runner.hpp>
#include <nct_detectors/postprocessing/candidate_parser.hpp>

#include <nct_core/ml/tensor.hpp>
#include <nct_core/log.hpp>

namespace nct::ml {

RelativeBox create_box(float shift) {
  return RelativeBox(shift, shift, shift + 10, shift + 10);
}

static void CandidateParserSingleClass(benchmark::State &state) {
  Log::disable();
  auto length = state.range(0);
  auto classes = Tensor1D<int>(length);
  auto confidences = Tensor1D<float>(length);
  auto boxes = Tensor2D<float>(length, 4);

  for (auto i = 0; i < length; i++) {
    auto box = create_box(i * 0.00001f);
    confidences[i] = 0.8 + 0.00001f * i;
    classes[i] = 0;
    boxes[i][0] = box.y1;
    boxes[i][1] = box.x1;
    boxes[i][2] = box.y2;
    boxes[i][3] = box.y1;
  }

  auto candidate_parser = CandidateParserFromSeparateTensors(Resolution(1000, 1000), true);
  auto nms_runner = NMSRunner();
  for (auto _ : state) { //NOLINT
    auto candidates = candidate_parser.parse(boxes, classes, confidences, CandidateParserSettings{0.6, {0}}); // NOLINT
  }
}

static void CandidateParserSingleClassOnly20percentAboveConfidence(benchmark::State &state) {
  Log::disable();
  auto length = state.range(0);
  auto classes = Tensor1D<int>(length);
  auto confidences = Tensor1D<float>(length);
  auto boxes = Tensor2D<float>(length, 4);

  for (auto i = 0; i < length; i++) {
    auto box = create_box(i * 0.00001f);
    confidences[i] = (i >= 0.8f * length) ? 0.8 + 0.00001f * i : 0.13f;
    classes[i] = 0;
    boxes[i][0] = box.y1;
    boxes[i][1] = box.x1;
    boxes[i][2] = box.y2;
    boxes[i][3] = box.y1;
  }

  auto candidate_parser = CandidateParserFromSeparateTensors(Resolution(1000, 1000), true);
  auto nms_runner = NMSRunner();
  for (auto _ : state) {  // NOLINT
    auto candidates = candidate_parser.parse(boxes, classes, confidences, CandidateParserSettings{0.6, {0}}); //NOLINT
  }
}

static void NMSRunnerSingleToLeft(benchmark::State &state) {
  Log::disable();
  auto length = state.range(0);

  auto candidates = DetectionCandidates();

  auto nms_runner = NMSRunner();
  for (auto _ : state) { //NOLINT
    candidates.clear();
    for (auto i = 0; i < length; i++) {
      candidates.emplace_back(
          create_box(0.0001f * i), 0.98f + 0.00001f * i
      );
    }
    nms_runner.run(candidates);
  }
}

static void NMSRunnerNoneToRemove(benchmark::State &state) {
  Log::disable();
  auto length = state.range(0);

  auto candidates = DetectionCandidates();

  auto nms_runner = NMSRunner();
  for (auto _ : state) { //NOLINT
    candidates.clear();
    for (auto i = 0; i < length; i++) {
      candidates.emplace_back(
          create_box(i * 10), 0.98f + 0.00001f * i
      );
    }
    nms_runner.run(candidates);
  }
}
BENCHMARK(CandidateParserSingleClass)
  ->Unit(benchmark::kMillisecond)
  ->Arg(100)
  ->Arg(1000)
  ->Arg(10000)
  ->Arg(100000);

BENCHMARK(CandidateParserSingleClassOnly20percentAboveConfidence)
  ->Unit(benchmark::kMillisecond)
  ->Arg(100)
  ->Arg(1000)
  ->Arg(10000)
  ->Arg(100000);

BENCHMARK(NMSRunnerSingleToLeft)
  ->Unit(benchmark::kMillisecond)
  ->Arg(100)
  ->Arg(1000)
  ->Arg(10000)
  ->Arg(100000);

BENCHMARK(NMSRunnerNoneToRemove)
  ->Unit(benchmark::kMillisecond)
  ->Arg(100)
  ->Arg(1000)
  ->Arg(10000)
  ->Arg(100000);
}

