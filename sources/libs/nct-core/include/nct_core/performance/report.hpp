#pragma once
#include <string>
#include "nct_core/time.hpp"
#include <unordered_map>
#include <optional>
#include <ostream>

namespace nct::perf {

using MeasurementTag = std::string_view;
using Timings = std::unordered_map<std::string, datetime::Microseconds>;

constexpr std::string_view CHECKPOINT_READING_FRAMES = "readingFrames";
constexpr std::string_view CHECKPOINT_READING_FRAMES_AND_PREPROCESS = "readingFramesAndPreprocess";
constexpr std::string_view CHECKPOINT_TOTAL = "total";
constexpr std::string_view CHECKPOINT_PREPROCESS = "preprocess";
constexpr std::string_view CHECKPOINT_TO_GPU = "gpuSync";
constexpr std::string_view CHECKPOINT_TO_CPU = "cpuSync";
constexpr std::string_view CHECKPOINT_INFERENCE = "inference";
constexpr std::string_view CHECKPOINT_POSTPROCESS = "postprocess";

struct Report {
  int batch_size;
  std::string name;
  Timings timings;

  explicit Report(int batch_size, const MeasurementTag &name, Timings &&timings);
  Report &operator+=(const Timings &rhs);
  Report &operator+=(const Report &rhs);
  Report &operator+=(const std::optional<Report> &rhs);

  bool operator==(const Report &rhs) const;
  bool operator!=(const Report &rhs) const;
  friend std::ostream &operator<<(std::ostream &os, const Report &report);
};

class ReportProbe {
 public:
  explicit ReportProbe(Timings &timings,
                       const datetime::HighResolutionTimestamp &timestamp = datetime::high_resolution_now());

  void report(const MeasurementTag &tag, const datetime::HighResolutionTimestamp now = datetime::high_resolution_now());

  void report_total(const MeasurementTag &tag = CHECKPOINT_TOTAL,
                    const datetime::HighResolutionTimestamp now = datetime::high_resolution_now());

 private:
  datetime::HighResolutionTimestamp start_timestamp_;
  datetime::HighResolutionTimestamp reference_timestamp_;
  Timings &timings_;
};

class PerformanceObservable {
 public:
  virtual ~PerformanceObservable() = default;

  [[nodiscard]] virtual std::optional<Report> get_last_performance_report() const;
};
}