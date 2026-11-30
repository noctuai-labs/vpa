#pragma once

#include "nct_core/performance/report.hpp"

namespace nct::ml {

/**
 * The base class for a model runner.
 * Defined to make a common type in case if the common part will be needed.
 */
class AModelRunner : public perf::PerformanceObservable {
 public:
  virtual ~AModelRunner() = default;
};



}